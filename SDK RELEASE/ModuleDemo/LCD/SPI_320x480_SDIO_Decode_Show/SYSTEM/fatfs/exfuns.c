#include "string.h"
#include "exfuns.h"
#include "fattester.h"	
#include "malloc.h"

#define FILE_MAX_TYPE_NUM		6	//FILE_MAX_TYPE_NUM
#define FILE_MAX_SUBT_NUM		13	//FILE_MAX_SUBT_NUM§³

 //?§Ò
uint8_t*const FILE_TYPE_TBL[FILE_MAX_TYPE_NUM][FILE_MAX_SUBT_NUM]=
{
{"BIN"},			//BIN?
{"LRC"},			//LRC?
{"NES"},			//NES?
{"TXT","C","H"},	//??
{"MP1","MP2","MP3","MP4","M4A","3GP","3G2","OGG","AAC","WMA","WAV","MID","FLAC"},//?
{"BMP","JPG","JPEG","GIF"},//??? 
};
///////////////////////////////?,?malloc?////////////////////////////////////////////
FATFS *fs[_VOLUMES];//??.	 
FIL *file;	  		//?1
FIL *ftemp;	  		//?2.
UINT br,bw;			//§Õ
FILINFO fileinfo;	//??
DIR dir;  			//??

uint8_t *fatbuf;			//SD?
///////////////////////////////////////////////////////////////////////////////////////
//?exfuns?
//?:0,?
//1,?
uint8_t exfuns_init(void)
{
	uint8_t i;
	for(i=0;i<_VOLUMES;i++)
	{
		fs[i]=(FATFS*)mymalloc(SRAMIN,sizeof(FATFS));	//?i?	
		if(!fs[i])break;
	}
	file=(FIL*)mymalloc(SRAMIN,sizeof(FIL));		//?file?
	ftemp=(FIL*)mymalloc(SRAMIN,sizeof(FIL));		//?ftemp?
	fatbuf=(uint8_t*)mymalloc(SRAMIN,512);				//?fatbuf?
	if(i==_VOLUMES&&file&&ftemp&&fatbuf)return 0;  //??,?.
	else return 1;	
}

//§³§Õ???§Õ?,,??.
uint8_t char_upper(uint8_t c)
{
	if(c<'A')return c;//,?.
	if(c>='a')return c-0x20;//?§Õ.
	else return c;//§Õ,?
}	      
//?
//fname:?
//?:0XFF,?????.
//		 ,¦Ë?,¦Ë?§³.
uint8_t f_typetell(uint8_t *fname)
{
	uint8_t tbuf[5];
	uint8_t *attr='\0';//?
	uint8_t i=0,j;
	while(i<250)
	{
		i++;
		if(*fname=='\0')break;//??.
		fname++;
	}
	if(i==250)return 0XFF;//?.
 	for(i=0;i<5;i++)//??
	{
		fname--;
		if(*fname=='.')
		{
			fname++;
			attr=fname;
			break;
		}
  	}
	strcpy((char *)tbuf,(const char*)attr);//copy
 	for(i=0;i<4;i++)tbuf[i]=char_upper(tbuf[i]);//??§Õ 
	for(i=0;i<FILE_MAX_TYPE_NUM;i++)	//?
	{
		for(j=0;j<FILE_MAX_SUBT_NUM;j++)//?
		{
			if(*FILE_TYPE_TBL[i][j]==0)break;//??§á?????.
			if(strcmp((const char *)FILE_TYPE_TBL[i][j],(const char *)tbuf)==0)//?
			{
				return (i<<4)|j;
			}
		}
	}
	return 0XFF;//??		 			   
}	 

//??
//drv:?("0:"/"1:")
//total:	 ¦ËKB
//free:?	 ¦ËKB
//?:0,.,
uint8_t exf_getfree(uint8_t *drv,uint32_t *total,uint32_t *free)
{
	FATFS *fs1;
	uint8_t res;
    uint32_t fre_clust=0, fre_sect=0, tot_sect=0;
    //??§Õ
    res =(uint32_t)f_getfree((const TCHAR*)drv, (DWORD*)&fre_clust, &fs1);
    if(res==0)
	{											   
	    tot_sect=(fs1->n_fatent-2)*fs1->csize;	//?
	    fre_sect=fre_clust*fs1->csize;			//?	   
#if _MAX_SS!=512				  				//§³512?,??512?
		tot_sect*=fs1->ssize/512;
		fre_sect*=fs1->ssize/512;
#endif	  
		*total=tot_sect>>1;	//¦Ë?KB
		*free=fre_sect>>1;	//¦Ë?KB 
 	}
	return res;
}	











