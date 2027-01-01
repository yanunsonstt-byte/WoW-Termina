// Only BI_RGB 24/32 bpp. Validate all bounds before passing pixels to GDI+.
static int bitmapSize(const U*h,N size){
 if(size<40||h[0]!=40||!h[1]||h[1]>10000||!h[2]||h[9]||h[8])return 0;
 N y=(int)h[2];if(y<0)y=-y;
 if(y>10000||y*h[1]>18000000||!(h[3]==0x180001||h[3]==0x200001)||h[4])return 0;
 N stride=(((N)h[1]*(h[3]>>16)+31)/32)*4;
 return stride*y+40<=size;
}
static U pngLength(const unsigned char*p,N sz){
 U n=0;
 if(sz>=20&&p[0]==137&&p[1]==80&&p[2]==78&&p[3]==71&&p[4]==13&&p[5]==10&&p[6]==26&&p[7]==10){
 for(N i=8;i+12<=sz&&i+12<=3145728;){
 N k=((N)p[i]<<24)+(p[i+1]<<16)+(p[i+2]<<8)+p[i+3];
 if(k==0&&p[i+4]=='I'&&p[i+5]=='E'&&p[i+6]=='N'&&p[i+7]=='D'){n=i+12;break;}i+=12+k;}
 }
 return n;
}
#ifndef SIM
extern int OpenClipboard(H),CloseClipboard(void),IsClipboardFormatAvailable(U),GlobalUnlock(H);
extern H GetClipboardData(U),GlobalLock(H);
extern N GlobalSize(H);
extern U RegisterClipboardFormatW(W*);
extern int GdiplusStartup(N*,H,H),GdipCreateBitmapFromGdiDib(H,H,H*),GdipSaveImageToStream(H,H,H,H),GdipDisposeImage(H),CreateStreamOnHGlobal(H,int,H*),GetHGlobalFromStream(H,H*);
extern void GdiplusShutdown(N);
static B clip[3145728];
static int extractPng(H data){
 N sz=GlobalSize(data);if(sz<20)return 0;
 B*p=GlobalLock(data);if(!p)return 0;
 U n=pngLength(p,sz);
 for(U i=0;i<n;i++)clip[i]=p[i];
 GlobalUnlock(data);return n;
}
static int convertDib(H data){
 N size=GlobalSize(data);B*src=GlobalLock(data);if(!src)return 0;
 int n=0;H bitmap=0,stream=0,encoded=0;N token=0;
 struct{U version;H fn;int bg,codecs;}cfg={1,0,0,1};
 U png[4]={0x557cf406,0x11d31a04,0x0000739a,0x2ef31ef8};
 if(bitmapSize((U*)src,size)&&!GdiplusStartup(&token,&cfg,0)){
 if(!GdipCreateBitmapFromGdiDib(src,src+40,&bitmap)&&!CreateStreamOnHGlobal(0,1,&stream)&&!GdipSaveImageToStream(bitmap,stream,png,0)&&!GetHGlobalFromStream(stream,&encoded))n=extractPng(encoded);
 if(stream){typedef U(*Release)(H);((Release)(*(H**)stream)[2])(stream);}
 if(bitmap)GdipDisposeImage(bitmap);GdiplusShutdown(token);}
 GlobalUnlock(data);return n;
}
static void attachmentOff(void);
static int pasteImage(int explicitClick){
 U fmt=RegisterClipboardFormatW(L"PNG");int hasPng=fmt&&IsClipboardFormatAvailable(fmt);
 if(!hasPng&&!IsClipboardFormatAvailable(8)){if(explicitClick)tip(TR(L"Copie uma captura com WIN + SHIFT + S.",L"Take a screenshot with WIN + SHIFT + S.",L"Haz una captura con WIN + SHIFT + S."));return 0;}
 if(!OpenClipboard(window)){tip(TR(L"Área de transferência ocupada. Tente novamente.",L"Clipboard busy. Try again.",L"Portapapeles ocupado. Inténtalo de nuevo."));return 1;}
 int n=hasPng?extractPng(GetClipboardData(fmt)):0;
 if(!n&&IsClipboardFormatAvailable(8))n=convertDib(GetClipboardData(8));
 CloseClipboard();
 if(!n){tip(TR(L"Não consegui colar. Recorte uma área menor ou anexe um PNG/JPG de até 3 MB.",L"Paste failed. Crop a smaller area or attach a PNG/JPG up to 3 MB.",L"No se pudo pegar. Recorta un área menor o adjunta un PNG/JPG de hasta 3 MB."));return 1;}
 clear(img64,len(img64));U size=cap(img64);jpeg=0;withImage=CryptBinaryToStringW(clip,n,0x40000001,img64,&size);
 for(int i=0;i<n;i++)((volatile B*)clip)[i]=0;
 if(withImage){SetWindowTextW(ui[10],TR(L"×  Remover",L"×  Remove",L"×  Quitar"));tip(TR(L"Print colado. Escreva sua pergunta e confirme o envio.",L"Screenshot attached. Ask your question and confirm sending.",L"Captura adjunta. Escribe tu pregunta y confirma el envío."));SetFocus(ask);}
 else {clear(img64,cap(img64));attachmentOff();tip(TR(L"Erro ao preparar a imagem.",L"Cannot prepare image.",L"Error al preparar la imagen."));}
 return 1;
}
#endif
