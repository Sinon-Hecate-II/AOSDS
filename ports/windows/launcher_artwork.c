#define COBJMACROS
#include "launcher_artwork.h"
#include <wincodec.h>
#include <string.h>

static HBITMAP decode_image(BYTE *data,DWORD length,int *width,int *height)
{
 IWICImagingFactory *factory=NULL;
 IWICStream *stream=NULL;
 IWICBitmapDecoder *decoder=NULL;
 IWICBitmapFrameDecode *frame=NULL;
 IWICFormatConverter *converter=NULL;
 HBITMAP bitmap=NULL; void *pixels=NULL;
 UINT w=0,h=0,count=0; GUID format;
 /* Only the embedded PNG is accepted. */
 const GUID *codec=NULL;
 const BYTE png[]={137,80,78,71,13,10,26,10};
 if(length>=sizeof(png) && !memcmp(data,png,sizeof(png)))codec=&GUID_ContainerFormatPng;
 if(!codec)return NULL;
 if(FAILED(CoCreateInstance(&CLSID_WICImagingFactory,NULL,CLSCTX_INPROC_SERVER,&IID_IWICImagingFactory,(void **)&factory)))goto done;
 if(FAILED(IWICImagingFactory_CreateStream(factory,&stream)) || FAILED(IWICStream_InitializeFromMemory(stream,data,length)))goto done;
 if(FAILED(IWICImagingFactory_CreateDecoder(factory,codec,NULL,&decoder)) || FAILED(IWICBitmapDecoder_Initialize(decoder,(IStream *)stream,WICDecodeMetadataCacheOnDemand)))goto done;
 if(FAILED(IWICBitmapDecoder_GetContainerFormat(decoder,&format)) || !IsEqualGUID(&format,codec))goto done;
 if(FAILED(IWICBitmapDecoder_GetFrameCount(decoder,&count)) || count!=1 || FAILED(IWICBitmapDecoder_GetFrame(decoder,0,&frame)))goto done;
 if(FAILED(IWICBitmapFrameDecode_GetSize(frame,&w,&h)) || !w || !h || w>8192 || h>8192 || (ULONGLONG)w*h>20000000u)goto done;
 if(FAILED(IWICImagingFactory_CreateFormatConverter(factory,&converter)) || FAILED(IWICFormatConverter_Initialize(converter,(IWICBitmapSource *)frame,&GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,NULL,0,WICBitmapPaletteTypeCustom)))goto done;
 BITMAPINFO info={0};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=(LONG)w;info.bmiHeader.biHeight=-(LONG)h;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;
 bitmap=CreateDIBSection(NULL,&info,DIB_RGB_COLORS,&pixels,NULL,0);
 if(!bitmap || FAILED(IWICFormatConverter_CopyPixels(converter,NULL,w*4,w*h*4,pixels))){if(bitmap)DeleteObject(bitmap);bitmap=NULL;goto done;}
 *width=(int)w;*height=(int)h;
done:
 if(converter)IWICFormatConverter_Release(converter);
 if(frame)IWICBitmapFrameDecode_Release(frame);
 if(decoder)IWICBitmapDecoder_Release(decoder);
 if(stream)IWICStream_Release(stream);
 if(factory)IWICImagingFactory_Release(factory);
 return bitmap;
}

/* The logo is embedded in the executable. No filesystem or network lookup. */
int launcher_artwork_load(LauncherArtwork *art)
{
 launcher_artwork_clear(art);
 HMODULE module=GetModuleHandleW(NULL);
 HRSRC resource=FindResourceW(module,MAKEINTRESOURCEW(AWDS_LOGO_RESOURCE_ID),MAKEINTRESOURCEW(10));
 if(!resource)return 0;
 HGLOBAL loaded=LoadResource(module,resource);
 BYTE *data=loaded?(BYTE *)LockResource(loaded):NULL;
 DWORD length=SizeofResource(module,resource);
 if(!data || !length)return 0;
 HRESULT hr=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
 if(FAILED(hr) && hr!=RPC_E_CHANGED_MODE)return 0;
 art->bitmap=decode_image(data,length,&art->width,&art->height);
 if(SUCCEEDED(hr))CoUninitialize();
 return art->bitmap!=NULL;
}
void launcher_artwork_clear(LauncherArtwork *art)
{
 if(art->bitmap)DeleteObject(art->bitmap);
 art->bitmap=NULL;art->width=art->height=0;
}
