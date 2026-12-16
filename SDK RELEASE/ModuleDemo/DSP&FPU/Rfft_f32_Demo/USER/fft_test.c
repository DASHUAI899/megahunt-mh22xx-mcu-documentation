/*
 * fft_test.c  —  CMSIS-DSP arm_rfft_fast_f32 速率测试 (512 / 1024 / 2048 点)
 *
 * 说明:
 *   1. 本工程内核为 Cortex-M3, 无 VFP。CMSIS-DSP 预编译库 arm_cortexM3l_math.lib
 *      是纯软浮点编译的, 内部 float 乘加最终落到 __aeabi_fmul / __aeabi_fadd /
 *      __aeabi_fsub 符号上; 而 mh22xx_dsp.c 用强符号把 ADD/SUB(含 frsub)/MUL/DIV
 *      覆写成了 DSP 硬件算子。F2I 覆盖不了(符号名 + 舍入语义两道坎, 见该文件注释),
 *      I2F 与 CMP 默认关闭。实测 FFT 链路只调用 fmul / fadd / fsub。
 *   2. 想对比纯软浮点的速度, 只需把 mh22xxLib/src/mh22xx_dsp.c 顶部的
 *      __MH_FPU_MUL / __MH_FPU_ADD / __MH_FPU_SUB / __MH_FPU_DIV 注释掉重编即可。
 *   3. 测试信号用 double 生成(双精度运算不在 __aeabi_f* 覆盖范围内, 不受硬件算子
 *      影响), 保证输入是干净的; 每轮用 memcpy 还原, 重建过程不进入计时区间。
 *   4. 计时优先用 DWT->CYCCNT(1 个 CPU 周期分辨率); 该芯片若未实现 DWT 则自动
 *      退化为 SysTick(8 周期分辨率)。
 *   5. 除了 FFT 端到端耗时, 还有一组单次浮点运算周期的微基准, 用来把 FFT 里的
 *      浮点部分和非浮点部分(循环/寻址/读写)分开看, 详见 Fpu_Bench()。
 *
 * 注意 (重要):
 *   arm_cortexM3l_math.lib 是新版 CMSIS-DSP 编的, 而 SDK 里的 arm_math.h 是老版,
 *   两者对 arm_rfft_fast_instance_f32 的理解不一致: 库的 arm_rfft_fast_init_f32
 *   不填 S->Sint.pTwiddle 和 S->pTwiddleRFFT, 老版头文件那边却要用它们, 结果是
 *   解引用 NULL(地址 0 上是中断向量表), 输出直接炸到 ~1e36。
 *   本文件用 Fft_InitRfft() 包了一层, 初始化后按点数把手动补上, 详见该函数注释。
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "mh22xx.h"
#include "bsp_delay.h"
#include "bsp_log.h"
#include "fft_test.h"
#include "arm_math.h"
#include "arm_common_tables.h"

#define FFT_MAX_N           2048U   /* 最大变换点数, 决定静态数组尺寸 */
#define FFT_TEST_LOOP       20U     /* 每种点数的重复测量次数 */
#define FPU_TEST_N          512U    /* 每个浮点算子的校验样本数 */
#define FPU_BENCH_N         20000U  /* 微基准: 每条依赖链的迭代次数 */
#define FPU_BENCH_REPEAT    5U      /* 微基准: 重复次数, 取最小值避开中断扰动 */

/* 测试信号: 双音, 频率正好落在第 37 / 91 根谱线上, 无频谱泄漏便于校验 */
#define FFT_TONE1_BIN       37U
#define FFT_TONE1_AMP       0.5
#define FFT_TONE2_BIN       91U
#define FFT_TONE2_AMP       0.25

/* DWT 周期计数器寄存器 (core_cm3.h 未定义 DWT, 这里直接给地址) */
#define DWT_CTRL_REG        (*(volatile uint32_t *)0xE0001000UL)
#define DWT_CYCCNT_REG      (*(volatile uint32_t *)0xE0001004UL)
#define DEMCR_REG           (*(volatile uint32_t *)0xE000EDFCUL)

#define SYSTICK_LOAD_MAX    0x00FFFFFFUL

static float32_t s_fftSrc[FFT_MAX_N];   /* 干净输入副本, 每档生成一次 */
static float32_t s_fftIn[FFT_MAX_N];    /* FFT 输入, arm_rfft_fast_f32 会原地破坏 */
static float32_t s_fftOut[FFT_MAX_N];   /* FFT 输出, 打包格式见 Fft_BinMag() */
static arm_rfft_fast_instance_f32 s_rfftInst;

static uint32_t s_sysclkHz;
static uint8_t  s_useDwt;
static uint32_t s_systickOverflow;
static uint32_t s_tickBegin;

/*---------------------------------------------------------------------------
 * 计时
 *-------------------------------------------------------------------------*/

static void Cycle_Init(void)
{
    uint32_t t0;

    DEMCR_REG      |= (1UL << 24);      /* TRCENA */
    DWT_CYCCNT_REG  = 0;
    DWT_CTRL_REG   |= (1UL << 0);       /* CYCCNTENA */

    t0 = DWT_CYCCNT_REG;
    delay_us(100);
    s_useDwt = (DWT_CYCCNT_REG != t0) ? 1U : 0U;
}

/*
 * 复检 CYCCNT 是否还在走。
 * 实测出现过开机自检通过、后面 CYCCNT 却停住的情况(周期数全 0)。这里在每个点数
 * 开始前复检一次, 一旦停住就自动降级到 SysTick(8 周期分辨率), 保证速率数据有效。
 */
static void Cycle_Recheck(void)
{
    uint32_t t0, t1;

    if (s_useDwt == 0U) {
        return;
    }

    t0 = DWT_CYCCNT_REG;
    delay_us(10);
    t1 = DWT_CYCCNT_REG;

    if (t1 == t0) {
        s_useDwt = 0U;
        printf("  [计时] DWT CYCCNT 已停止 (DWT_CTRL=%08lX), 本档改用 SysTick\n",
               (unsigned long)DWT_CTRL_REG);
    }
}

static void Cycle_Begin(void)
{
    if (s_useDwt != 0U) {
        s_tickBegin = DWT_CYCCNT_REG;
    }
    else {
        SysTick->CTRL = 0;
        SysTick->LOAD = SYSTICK_LOAD_MAX;
        SysTick->VAL  = 0;
        s_systickOverflow = 0;
        SysTick->CTRL = SysTick_CTRL_ENABLE_Msk;    /* CLKSOURCE = 0 -> HCLK/8 */
    }
}

static uint32_t Cycle_End(void)
{
    uint32_t elapsed;

    if (s_useDwt != 0U) {
        return (DWT_CYCCNT_REG - s_tickBegin);
    }

    /* 读 CTRL 会清 COUNTFLAG; 单次 FFT 远小于 24bit 量程, 区间内最多溢出一次 */
    if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0U) {
        s_systickOverflow++;
    }
    SysTick->CTRL = 0;

    elapsed = s_systickOverflow * (SYSTICK_LOAD_MAX + 1UL) + (SYSTICK_LOAD_MAX - SysTick->VAL);
    return elapsed * 8UL;
}

/*---------------------------------------------------------------------------
 * 浮点算子校验
 *
 * 基准用 double: 双精度运算走 __aeabi_d*, 不在硬件算子覆盖范围内, 是干净的参考。
 * (单次乘/加/减/除的结果, double 算完再舍入到 float, 与直接正确舍入的 float
 *  结果一致 —— 53 位有效位 >= 2*24+2, 不存在双舍入问题)
 *-------------------------------------------------------------------------*/

static uint32_t FloatBits(float32_t v)
{
    uint32_t bits;

    memcpy(&bits, &v, sizeof(bits));
    return bits;
}

/* 整型 LCG, 全程整数运算造出伪随机位模式 */
static uint32_t Fpu_Lcg(uint32_t *pState)
{
    *pState = (*pState) * 1103515245UL + 12345UL;
    return (*pState >> 8);
}

/* 拼出一个一般的浮点数: 随机符号 + 指数 2^-9..2^11 + 随机尾数 */
static float32_t Fpu_RandFloat(uint32_t *pState)
{
    uint32_t bits;

    bits  = (Fpu_Lcg(pState) & 0x80000000UL);
    bits |= (((Fpu_Lcg(pState) & 0xFFU) % 21U) + 118U) << 23;
    bits |= (Fpu_Lcg(pState) & 0x007FFFFFUL);

    return *(float32_t *)&bits;
}

static void Fpu_PrintBad(const char *item, uint32_t err, uint32_t total,
                         float32_t a, float32_t b, float32_t got, float32_t exp)
{
    if (err == 0U) {
        printf("   %-22s : PASS (%u 例)\n", item, (unsigned int)total);
    }
    else {
        printf("   %-22s : FAIL %u/%u 例\n", item, (unsigned int)err, (unsigned int)total);
        printf("        首例 a=%08lX b=%08lX 得到=%08lX 期望=%08lX\n",
               (unsigned long)FloatBits(a), (unsigned long)FloatBits(b),
               (unsigned long)FloatBits(got), (unsigned long)FloatBits(exp));
        printf("        (十进制 a=%g b=%g 得到=%g 期望=%g)\n",
               (double)a, (double)b, (double)got, (double)exp);
    }
}

/* mh22xx_dsp.c 覆盖掉的 AEABI 反向减法符号。
 * 语义是 __aeabi_frsub(a, b) = b - a (已由 __aeabi_drsub 反汇编确认)。
 * 必须显式调用才验得到它 —— 普通的 a - b  armcc 生成的是 __aeabi_fsub。 */
extern float __aeabi_frsub(float a, float b);

/* 一般值的二元运算扫描 */
static void Fpu_CheckBinary(const char *name, uint32_t op)
{
    uint32_t  seed = 0x12345678UL + op;
    uint32_t  i, err = 0U;
    float32_t badA = 0.0f, badB = 0.0f, badGot = 0.0f, badExp = 0.0f;

    for (i = 0U; i < FPU_TEST_N; i++) {
        volatile float32_t a = Fpu_RandFloat(&seed);
        volatile float32_t b = Fpu_RandFloat(&seed);
        float32_t got, exp;
        double    da = (double)a, db = (double)b;

        switch (op) {
            case 0U:  got = a * b; exp = (float32_t)(da * db); break;
            case 1U:  got = a + b; exp = (float32_t)(da + db); break;
            case 2U:  got = a - b; exp = (float32_t)(da - db); break;
            case 3U:  got = a / b; exp = (float32_t)(da / db); break;
            default:  got = __aeabi_frsub(a, b); exp = (float32_t)(db - da); break;
        }

        if (FloatBits(got) != FloatBits(exp)) {
            if (err == 0U) { badA = a; badB = b; badGot = got; badExp = exp; }
            err++;
        }
    }

    Fpu_PrintBad(name, err, FPU_TEST_N, badA, badB, badGot, badExp);
}

/*
 * 背靠背依赖链校验 —— 复现 FFT 蝶形的运算模式。
 * 每步结果立刻参与下一步, 专门用来抓"硬件算子还没算出结果就读走"这类时序问题:
 * 单点孤立测试因为两条指令间隔大, 是抓不到的。
 *
 * 注意: 512 步链式累积的舍入误差本来就与 double 基准不同, 所以这里比的是相对
 * 误差而不是位级相等; 真出问题(读到上一次的结果)时误差会是 O(1) 量级。
 */
static void Fpu_CheckChain(void)
{
    volatile float32_t s0 = 0.5f, s1 = 0.25f;
    double    d0 = 0.5, d1 = 0.25;
    uint32_t  seed = 0xDEADBEEFUL;
    uint32_t  i, used = 0U;
    double    mag, denom, relErr;

    for (i = 0U; i < FPU_TEST_N; i++) {
        double r1 = (double)Fpu_RandFloat(&seed);
        double r2 = (double)Fpu_RandFloat(&seed);
        double dw1, dw2, fw1, fw2;
        volatile float32_t w1, w2;
        float32_t t;
        double    dt;

        /* 归一成单位复数, 保证是纯旋转、模长不衰减(否则 512 步后全部下溢成 0) */
        mag = sqrt(r1 * r1 + r2 * r2);
        if (mag < 1.0e-3) {
            continue;
        }
        dw1 = r1 / mag;
        dw2 = r2 / mag;
        w1  = (float32_t)dw1;
        w2  = (float32_t)dw2;

        /* 基准也用舍入后的 float 旋转因子, 否则两边差异里混进了旋转因子本身的差 */
        fw1 = (double)w1;
        fw2 = (double)w2;

        t  = s0 * w1 - s1 * w2;
        s1 = s0 * w2 + s1 * w1;
        s0 = t;

        dt = d0 * fw1 - d1 * fw2;
        d1 = d0 * fw2 + d1 * fw1;
        d0 = dt;

        used++;
    }

    denom  = fabs(d0) + fabs(d1);
    relErr = (fabs((double)s0 - d0) + fabs((double)s1 - d1)) / (denom + 1.0e-30);

    printf("   %-22s : %s  (%u 步, 相对误差 %.3e)\n", "蝶形依赖链",
           (relErr < 1.0e-3) ? "PASS" : "FAIL", (unsigned int)used, relErr);
    if (relErr >= 1.0e-3) {
        printf("        硬件结果 s0=%g s1=%g\n", (double)s0, (double)s1);
        printf("        基准结果 s0=%g s1=%g\n", d0, d1);
    }
}

/* 单目运算: int->float 与 float->int */
static void Fpu_CheckCast(void)
{
    uint32_t  seed = 0x0BADF00DUL;
    uint32_t  i, errI2F = 0U, errF2I = 0U;
    float32_t i2fGot = 0.0f, i2fExp = 0.0f;
    float32_t f2iGot = 0.0f, f2iExp = 0.0f;

    for (i = 0U; i < FPU_TEST_N; i++) {
        /* 样本量级要随机拉开, 让约四成样本落在 |i| > 2^24 的区间。24 位尾数的
         * float 能精确表示所有 |i| < 2^24 的整数, 那种样本转换根本不需要舍入,
         * 测不出舍入行为。(最初取 ±2^23, 512 例全是精确样本, 是个退化判据。)
         *
         * 注意 Fpu_Lcg 返回的是 state>>8, 高 8 位恒为 0, 必须用两次拼出完整 32 位
         * —— 只用一次的话 (rnd>>28) 恒为 0, 右移量恒为 0, 量级根本拉不开。 */
        uint32_t rnd = ((uint32_t)Fpu_Lcg(&seed) << 8) | (Fpu_Lcg(&seed) & 0xFFU);
        volatile int32_t   iv = (int32_t)(rnd >> ((rnd >> 28) & 0x0FU));
        volatile float32_t fv;
        volatile double    dv;      /* 期望值中转站, 见下 */
        uint32_t bits;

        /* int -> float。__MH_FPU_I2F 默认关闭时走库里的 fflti.o; 打开后这一项
         * 就变成对硬件 F_I2F 的位级校验。
         *
         * 期望值必须经 volatile double 中转一趟。直接写 (float32_t)(double)iv
         * 的话, armcc 会认定它与 (float32_t)iv 恒等, 把整个判据优化掉 ——
         * 实测反汇编里连比较指令都不剩, 这一项会无条件 PASS。 */
        fv = (float32_t)iv;
        dv = (double)iv;
        if (FloatBits(fv) != FloatBits((float32_t)dv)) {
            if (errI2F == 0U) { i2fGot = fv; i2fExp = (float32_t)dv; }
            errI2F++;
        }

        /* float -> int (向零舍入), 构造 2^13..2^20 范围的正数 */
        bits  = (((Fpu_Lcg(&seed) & 0xFFU) % 8U) + 140U) << 23;
        bits |= (Fpu_Lcg(&seed) & 0x007FFFFFUL);
        fv    = *(float32_t *)&bits;

        /* C 强转的符号是 __aeabi_f2iz (向零截断)。mh22xx_dsp.c 没有覆盖它, 应通过。
         * 注意 __aeabi_f2i 是另一个符号, 覆盖它编译器根本不会调用 —— 别去加。
         * 同样要经 dv 中转, 否则 (int)fv 与 (int)(double)fv 会被折叠成恒等。 */
        dv = (double)fv;
        if ((int32_t)fv != (int32_t)dv) {
            if (errF2I == 0U) { f2iGot = (float32_t)(int32_t)fv; f2iExp = (float32_t)(int32_t)dv; }
            errF2I++;
        }
    }

    Fpu_PrintBad("int -> float", errI2F, FPU_TEST_N, 0.0f, 0.0f, i2fGot, i2fExp);
    Fpu_PrintBad("float -> int", errF2I, FPU_TEST_N, 0.0f, 0.0f, f2iGot, f2iExp);
}

/* 浮点比较: armcc 生成 __aeabi_cfrcmple, 被 __MH_FPU_CMP 覆盖 */
static void Fpu_CheckCompare(void)
{
    uint32_t seed = 0x2468ACE0UL;
    uint32_t i, errLt = 0U, errGt = 0U;
    float32_t badLtA = 0.0f, badLtB = 0.0f;
    float32_t badGtA = 0.0f, badGtB = 0.0f;

    for (i = 0U; i < FPU_TEST_N; i++) {
        volatile float32_t a = Fpu_RandFloat(&seed);
        volatile float32_t b = Fpu_RandFloat(&seed);
        uint32_t gotLt, gotGt, expLt, expGt;

        gotLt = (a < b) ? 1U : 0U;
        gotGt = (a > b) ? 1U : 0U;
        expLt = ((double)a < (double)b) ? 1U : 0U;
        expGt = ((double)a > (double)b) ? 1U : 0U;

        if (gotLt != expLt) { if (errLt == 0U) { badLtA = a; badLtB = b; } errLt++; }
        if (gotGt != expGt) { if (errGt == 0U) { badGtA = a; badGtB = b; } errGt++; }
    }

    printf("   %-22s : %s (%u 例)\n", "a < b",
           (errLt == 0U) ? "PASS" : "FAIL", (unsigned int)FPU_TEST_N);
    if (errLt != 0U) {
        printf("        错 %u 例, 首例 a=%08lX b=%08lX\n", (unsigned int)errLt,
               (unsigned long)FloatBits(badLtA), (unsigned long)FloatBits(badLtB));
    }
    printf("   %-22s : %s (%u 例)\n", "a > b",
           (errGt == 0U) ? "PASS" : "FAIL", (unsigned int)FPU_TEST_N);
    if (errGt != 0U) {
        printf("        错 %u 例, 首例 a=%08lX b=%08lX\n", (unsigned int)errGt,
               (unsigned long)FloatBits(badGtA), (unsigned long)FloatBits(badGtB));
    }
}

/*---------------------------------------------------------------------------
 * 单次浮点运算周期微基准
 *
 * 依赖链: 每步结果立刻参与下一步, 无法重叠流水, 量到的是单次运算的延迟而不是吞吐。
 * 操作数放在寄存器里(非 volatile), 循环体只有参数搬移 + BL __aeabi_f* + 结果搬回,
 * 没有内存访问干扰。
 *
 * 注意: 打出来的数值含软浮点 ABI 的调用开销(参数搬移 + BL + 结果搬回 + 循环控制),
 * 这部分在硬件/软浮点两种配置下是一样的。所以要看的差值才是算子本身的收益:
 *     硬件算子净收益 = 软浮点周期/次 - 硬件周期/次
 * 最后一行"空循环"给出循环控制的底噪, 用来估计这层公共开销的量级。
 *-------------------------------------------------------------------------*/

/* 防止整条链被优化掉的 sink (写在计时区间外) */
static volatile float32_t s_benchSinkF;
static volatile uint32_t  s_benchSinkU;

static float32_t Fpu_BenchChain(uint32_t op, uint32_t n)
{
    float32_t a = 1.0f;
    float32_t b = 1.0000001f;   /* 四条链的数值都稳定, 不溢出也不下溢成非规格化数 */
    uint32_t  i;

    switch (op) {
        case 0U:  for (i = 0U; i < n; i++) { a = a * b; } break;
        case 1U:  for (i = 0U; i < n; i++) { a = a + b; } break;
        case 2U:  for (i = 0U; i < n; i++) { a = a - b; } break;
        default:  for (i = 0U; i < n; i++) { a = a / b; } break;
    }
    return a;
}

static uint32_t Fpu_BenchEmpty(uint32_t n)
{
    uint32_t i, k = 0U;

    for (i = 0U; i < n; i++) {
        k = k + 1U;
    }
    return k;
}

static void Fpu_BenchPrint(const char *name, uint32_t best, uint32_t n)
{
    uint32_t per100 = (best * 100UL) / n;

    printf("   %-8s : %lu.%02lu 周期/次\n", name,
           (unsigned long)(per100 / 100UL), (unsigned long)(per100 % 100UL));
}

static void Fpu_BenchOp(const char *name, uint32_t op)
{
    uint32_t  r, cyc, best = 0xFFFFFFFFUL;
    float32_t acc = 0.0f;

    for (r = 0U; r < FPU_BENCH_REPEAT; r++) {
        Cycle_Begin();
        acc = Fpu_BenchChain(op, FPU_BENCH_N);
        cyc = Cycle_End();

        s_benchSinkF = acc;             /* 计时区间外, 纯粹为了防优化 */
        if (cyc < best) { best = cyc; }
    }

    Fpu_BenchPrint(name, best, FPU_BENCH_N);
}

static void Fpu_BenchEmptyOp(void)
{
    uint32_t r, cyc, best = 0xFFFFFFFFUL, acc = 0U;

    for (r = 0U; r < FPU_BENCH_REPEAT; r++) {
        Cycle_Begin();
        acc = Fpu_BenchEmpty(FPU_BENCH_N);
        cyc = Cycle_End();

        s_benchSinkU = acc;             /* 计时区间外, 纯粹为了防优化 */
        if (cyc < best) { best = cyc; }
    }

    Fpu_BenchPrint("空循环", best, FPU_BENCH_N);
}

static void Fpu_Bench(void)
{
    if (s_useDwt == 0U) {
        printf("\n单次浮点运算周期: 跳过 (无 DWT, SysTick 分辨率不够)\n");
        return;
    }

    printf("\n单次浮点运算周期 (依赖链 %u 次 x %u 轮, 取最小值):\n",
           (unsigned int)FPU_BENCH_N, (unsigned int)FPU_BENCH_REPEAT);
    Fpu_BenchOp("fmul", 0U);
    Fpu_BenchOp("fadd", 1U);
    Fpu_BenchOp("fsub", 2U);
    Fpu_BenchOp("fdiv", 3U);
    Fpu_BenchEmptyOp();
    printf("   注: 数值含软浮点 ABI 调用开销(两种配置下相同);\n");
    printf("       \"空循环\"给出循环底噪, 相减可粗估算子本体费用。\n");
}

static void Fpu_Validate(void)
{
    printf("\n浮点算子校验 (基准 = double 软浮点):\n");
    Fpu_CheckBinary("fmul 一般值", 0U);
    Fpu_CheckBinary("fadd 一般值", 1U);
    Fpu_CheckBinary("fsub 一般值", 2U);
    Fpu_CheckBinary("fdiv 一般值", 3U);
    Fpu_CheckBinary("frsub 反向减", 4U);
    Fpu_CheckCast();
    Fpu_CheckCompare();
    Fpu_CheckChain();
}

/*---------------------------------------------------------------------------
 * RFFT 初始化 (补旋转因子指针 —— 这一步不能省, 原因见下)
 *-------------------------------------------------------------------------*/

/*
 * RFFT 初始化 + 补旋转因子指针。
 *
 * arm_cortexM3l_math.lib 是新版 CMSIS-DSP 编的, 它的 arm_rfft_fast_init_f32 只填了
 * fftLen / pBitRevTable / bitRevLength / fftLenRFFT, 两个旋转因子指针留空(NULL);
 * 而 SDK 里的 arm_math.h 是老版结构, arm_cfft_f32 / arm_rfft_fast_f32 会去用这两个
 * 指针 —— 结果就是解引用空指针, 从地址 0 读"旋转因子"。地址 0 上是中断向量表,
 * 里面全是 0x0800xxxx / 0x2000xxxx 这样的指针值(~1e8), 乘上去输出直接炸到 ~1e36。
 *
 * 库里 twiddleCoef_* 和 twiddleCoef_rfft_* 两张表都是有的, 这里按点数补回去。
 * 对应的 CFFT 长度是 n/2, 所以用 twiddleCoef_(n/2)。
 */
static arm_status Fft_InitRfft(arm_rfft_fast_instance_f32 *S, uint16_t n)
{
    arm_status status = arm_rfft_fast_init_f32(S, n);

    if (status != ARM_MATH_SUCCESS) {
        return status;
    }

    switch (n) {
        case 512U:
            S->Sint.pTwiddle = (float32_t *)twiddleCoef_256;
            S->pTwiddleRFFT  = (float32_t *)twiddleCoef_rfft_512;
            break;
        case 1024U:
            S->Sint.pTwiddle = (float32_t *)twiddleCoef_512;
            S->pTwiddleRFFT  = (float32_t *)twiddleCoef_rfft_1024;
            break;
        case 2048U:
            S->Sint.pTwiddle = (float32_t *)twiddleCoef_1024;
            S->pTwiddleRFFT  = (float32_t *)twiddleCoef_rfft_2048;
            break;
        default:
            return ARM_MATH_ARGUMENT_ERROR;
    }

    return ARM_MATH_SUCCESS;
}

/*---------------------------------------------------------------------------
 * 测试信号与谱线读取
 *-------------------------------------------------------------------------*/

/*
 * 用 double 生成双音信号, 最后一次性舍入到 float —— 全程不经过被硬件覆盖的
 * float 算子, 保证喂给 FFT 的数据是干净的。
 */
static void Fft_GenTestSignal(float32_t *pBuf, uint16_t n)
{
    uint32_t i;
    double   dTwoPi = 6.283185307179586476925286766559;
    double   dn     = (double)n;

    for (i = 0U; i < (uint32_t)n; i++) {
        double theta = dTwoPi * (double)i / dn;

        pBuf[i] = (float32_t)(FFT_TONE1_AMP * sin(theta * (double)FFT_TONE1_BIN)
                            + FFT_TONE2_AMP * sin(theta * (double)FFT_TONE2_BIN));
    }
}

/*
 * 读取第 bin 根谱线的幅度 (用 double 累加, 避免校验环节自身受硬件算子影响)。
 * arm_rfft_fast_f32 输出打包格式:
 *   pOut[0]             = 直流(实部)
 *   pOut[1]             = 奈奎斯特(实部)
 *   pOut[2k],pOut[2k+1] = 第 k 根谱线的实部 / 虚部,  k = 1 .. n/2-1
 */
static double Fft_BinMag(const float32_t *pOut, uint16_t n, uint32_t bin)
{
    double re, im;

    if (bin == 0U) {
        return fabs((double)pOut[0]);
    }
    if (bin == (uint32_t)(n >> 1)) {
        return fabs((double)pOut[1]);
    }

    re = (double)pOut[2U * bin];
    im = (double)pOut[2U * bin + 1U];
    return sqrt(re * re + im * im);
}

/*
 * Parseval 校验: 时域能量应等于频域能量。
 * 这是与谱线打包方式无关的独立判据, 能整体判断变换是否算对。
 * 实数序列: sum|x[n]|^2 = ( |X[0]|^2 + |X[N/2]|^2 + 2*sum_{k=1..N/2-1}|X[k]|^2 ) / N
 */
static double Fft_CheckParseval(const float32_t *pIn, const float32_t *pOut, uint16_t n)
{
    uint32_t k;
    double   timeEnergy = 0.0, freqEnergy;

    for (k = 0U; k < (uint32_t)n; k++) {
        timeEnergy += (double)pIn[k] * (double)pIn[k];
    }

    freqEnergy  = (double)pOut[0] * (double)pOut[0];
    freqEnergy += (double)pOut[1] * (double)pOut[1];
    for (k = 1U; k < (uint32_t)(n >> 1); k++) {
        double re = (double)pOut[2U * k];
        double im = (double)pOut[2U * k + 1U];
        freqEnergy += 2.0 * (re * re + im * im);
    }

    if (timeEnergy <= 0.0 || freqEnergy <= 0.0) {
        return -1.0;
    }
    return freqEnergy / (timeEnergy * (double)n);   /* 正常应为 1.0 */
}

/*---------------------------------------------------------------------------
 * 单点数的速率测试
 *-------------------------------------------------------------------------*/
static void FftTest_OneSize(uint16_t n)
{
    arm_status status;
    uint32_t   i;
    uint32_t   cycInit;
    uint32_t   cycTotal = 0U;
    uint32_t   cycMin   = 0xFFFFFFFFUL;
    uint32_t   usPerCall;
    double     mag1, mag2, exp1, exp2, dc, parseval;

    printf("\n-------------------- %u 点 --------------------\n", (unsigned int)n);

    Cycle_Recheck();
    printf("  计时源         : %s (CYCCNT=%lu, DWT_CTRL=%08lX)\n",
           (s_useDwt != 0U) ? "DWT" : "SysTick",
           (unsigned long)DWT_CYCCNT_REG, (unsigned long)DWT_CTRL_REG);

    Fft_GenTestSignal(s_fftSrc, n);         /* 干净副本, 只生成一次 */

    Cycle_Begin();
    status = Fft_InitRfft(&s_rfftInst, n);
    cycInit = Cycle_End();

    if (status != ARM_MATH_SUCCESS) {
        printf("  Fft_InitRfft 返回 %d, 跳过\n", (int)status);
        return;
    }
    printf("  初始化周期数   : %lu\n", (unsigned long)cycInit);

    for (i = 0U; i < FFT_TEST_LOOP; i++) {
        uint32_t cyc;

        memcpy(s_fftIn, s_fftSrc, (uint32_t)n * sizeof(float32_t));   /* 还原输入, 不计时 */

        Cycle_Begin();
        arm_rfft_fast_f32(&s_rfftInst, s_fftIn, s_fftOut, 0U);
        cyc = Cycle_End();

        cycTotal += cyc;
        if (cyc < cycMin) {
            cycMin = cyc;
        }
    }

    usPerCall = cycMin / (s_sysclkHz / 1000000UL);

    /* 幅值 A 的单音在谱上幅度为 A*n/2 */
    exp1 = (FFT_TONE1_AMP * 0.5) * (double)n;
    exp2 = (FFT_TONE2_AMP * 0.5) * (double)n;

    mag1     = Fft_BinMag(s_fftOut, n, FFT_TONE1_BIN);
    mag2     = Fft_BinMag(s_fftOut, n, FFT_TONE2_BIN);
    dc       = Fft_BinMag(s_fftOut, n, 0U);
    parseval = Fft_CheckParseval(s_fftSrc, s_fftOut, n);

    printf("  单次周期(最小): %lu\n", (unsigned long)cycMin);
    printf("  单次周期(平均): %lu\n", (unsigned long)(cycTotal / FFT_TEST_LOOP));
    printf("  单次耗时       : %lu us\n", (unsigned long)usPerCall);
    printf("  %u 号谱线幅度  : %.2f (期望 %.2f)\n", (unsigned int)FFT_TONE1_BIN, mag1, exp1);
    printf("  %u 号谱线幅度  : %.2f (期望 %.2f)\n", (unsigned int)FFT_TONE2_BIN, mag2, exp2);
    printf("  直流分量       : %.2f (期望 ~0)\n", dc);
    printf("  Parseval 比值  : %.4f (期望 1.0000)\n", parseval);

    if (fabs(mag1 - exp1) < (0.02 * exp1) &&
        fabs(mag2 - exp2) < (0.02 * exp2) &&
        dc < (0.01 * exp1) &&
        fabs(parseval - 1.0) < 0.01) {
        printf("  校验           : PASS\n");
    }
    else {
        printf("  校验           : FAIL\n");
        if (parseval < 0.0) {
            printf("     -> 输入或输出全零/异常\n");
        }
        else if (fabs(parseval - 1.0) >= 0.01) {
            printf("     -> 能量不守恒, 变换本身算错了\n");
        }
        else {
            printf("     -> 能量守恒但谱线位置/幅度不对, 疑似输出打包格式与假设不符\n");
        }
    }
}

/*---------------------------------------------------------------------------
 * 对外入口
 *-------------------------------------------------------------------------*/
void FftTest_Run(uint32_t sysclkHz)
{
    s_sysclkHz = sysclkHz;

    printf("\n");
    printf("==================================================\n");
    printf(" CMSIS-DSP arm_rfft_fast_f32 速率测试\n");
    printf(" SYSCLK   : %lu Hz (%lu MHz)\n",
           (unsigned long)sysclkHz, (unsigned long)(sysclkHz / 1000000UL));
    printf(" 重复次数 : %u 次/点数\n", (unsigned int)FFT_TEST_LOOP);

    Cycle_Init();
    printf(" 计时源   : %s\n",
           (s_useDwt != 0U) ? "DWT CYCCNT (1 周期分辨率)" : "SysTick (8 周期分辨率)");

    Fpu_Validate();
    Fpu_Bench();

    FftTest_OneSize(512U);
    FftTest_OneSize(1024U);
    FftTest_OneSize(2048U);

    printf("\n==================================================\n");
}
