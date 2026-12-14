// Notlara yapistirilan resimler: okuma (EXIF yonu ile), panodan alma, PNG olarak saklama. Pikseller 0xRRGGBB, seffaf yerler beyaz
#pragma once
struct Pic{int w=0,h=0;vector<u32> px;};
static bool picName(const wstring&p){size_t d=p.rfind(L'.');if(d==wstring::npos)return false;wstring e=p.substr(d+1);for(auto&c:e)if(c>='A'&&c<='Z')c+=32;for(auto*q:{L"png",L"jpg",L"jpeg",L"gif",L"bmp",L"webp",L"tif",L"tiff",L"heic",L"ico",L"jfif"})if(e==q)return true;return false;}
#ifdef __APPLE__
static bool picOf(bool ok,Pic&o,std::vector<unsigned>&v){if(ok)o.px.assign(v.begin(),v.end());return ok;}
static bool picRead(const wstring&f,int m,Pic&o){std::vector<unsigned> v;bool ok=mac_picRead(w_path(f),m,o.w,o.h,v);return picOf(ok,o,v);}
static bool picClip(int m,Pic&o,wstring&){std::vector<unsigned> v;bool ok=mac_picClip(m,o.w,o.h,v);return picOf(ok,o,v);}
static bool picWrite(const wstring&f,const Pic&p){return mac_picWrite(w_path(f),p.w,p.h,(const unsigned*)p.px.data());}
#else
static IWICImagingFactory*wic(){static IWICImagingFactory*f=0;if(!f){CoInitializeEx(0,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);CoCreateInstance(CLSID_WICImagingFactory,0,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&f));}return f;}
// uzun kenar m'ye kucultulur (buyutulmez)
static bool picFrom(IWICBitmapSource*s,int m,WICBitmapTransformOptions rot,Pic&o){UINT w=0,h=0;if(FAILED(s->GetSize(&w,&h))||!w||!h||w>30000||h>30000)return false;UINT W_=w,H=h;if((int)(std::max)(w,h)>m){double k=m/(double)(std::max)(w,h);W_=(std::max)(1u,(UINT)(w*k+.5));H=(std::max)(1u,(UINT)(h*k+.5));}
  bool ok=false;IWICBitmapScaler*c=0;IWICFormatConverter*v=0;IWICBitmapFlipRotator*r=0;IWICBitmap*b=0;auto*f=wic();
  if(SUCCEEDED(f->CreateFormatConverter(&v))&&SUCCEEDED(v->Initialize(s,GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,0,0,WICBitmapPaletteTypeCustom))&&SUCCEEDED(f->CreateBitmapScaler(&c))&&SUCCEEDED(c->Initialize(v,W_,H,WICBitmapInterpolationModeFant))&&SUCCEEDED(f->CreateBitmapFromSource(c,WICBitmapCacheOnLoad,&b))&&SUCCEEDED(f->CreateBitmapFlipRotator(&r))&&SUCCEEDED(r->Initialize(b,rot))&&SUCCEEDED(r->GetSize(&W_,&H))){
    o.w=W_;o.h=H;o.px.resize((size_t)W_*H);ok=SUCCEEDED(r->CopyPixels(0,W_*4,W_*H*4,(BYTE*)o.px.data()));for(auto&p:o.px){u32 a=255-(p>>24);p=((p>>16&255)+a)<<16|((p>>8&255)+a)<<8|((p&255)+a);}}
  if(r)r->Release();if(b)b->Release();if(c)c->Release();if(v)v->Release();return ok;}
static bool picRead(const wstring&f,int m,Pic&o){if(!wic())return false;IWICBitmapDecoder*d=0;IWICBitmapFrameDecode*q=0;bool ok=false;if(SUCCEEDED(wic()->CreateDecoderFromFilename(f.c_str(),0,GENERIC_READ,WICDecodeMetadataCacheOnDemand,&d))&&SUCCEEDED(d->GetFrame(0,&q))){int rot=1;IWICMetadataQueryReader*e=0;
    if(SUCCEEDED(q->GetMetadataQueryReader(&e))){PROPVARIANT v;PropVariantInit(&v);if(SUCCEEDED(e->GetMetadataByName(L"System.Photo.Orientation",&v))&&v.vt==VT_UI2)rot=v.uiVal;PropVariantClear(&v);e->Release();}
    ok=picFrom(q,m,rot==3?WICBitmapTransformRotate180:rot==6?WICBitmapTransformRotate90:rot==8?WICBitmapTransformRotate270:WICBitmapTransformRotate0,o);}
  if(q)q->Release();if(d)d->Release();return ok;}
// panodaki resim ya da kopyalanmis resim dosyasi. Yazi da varsa (Word, Excel) yazi tercih edilir
static bool picClip(int m,Pic&o,wstring&file){if(!OpenClipboard(hMain))return false;bool ok=false;if(HDROP h=(HDROP)GetClipboardData(CF_HDROP)){wchar_t b[1024];if(DragQueryFileW(h,0,b,1024)&&picName(b))file=b;}
  else if(!IsClipboardFormatAvailable(CF_UNICODETEXT))if(HBITMAP h=(HBITMAP)GetClipboardData(CF_BITMAP)){IWICBitmap*b=0;if(wic()&&SUCCEEDED(wic()->CreateBitmapFromHBITMAP(h,0,WICBitmapIgnoreAlpha,&b))){ok=picFrom(b,m,WICBitmapTransformRotate0,o);b->Release();}}
  CloseClipboard();return file.empty()?ok:picRead(file,m,o);}
static bool picWrite(const wstring&f,const Pic&p){if(!wic())return false;IWICStream*s=0;IWICBitmapEncoder*e=0;IWICBitmapFrameEncode*q=0;IWICBitmap*b=0;bool ok=SUCCEEDED(wic()->CreateStream(&s))&&SUCCEEDED(s->InitializeFromFilename(f.c_str(),GENERIC_WRITE))&&SUCCEEDED(wic()->CreateEncoder(GUID_ContainerFormatPng,0,&e))&&SUCCEEDED(e->Initialize(s,WICBitmapEncoderNoCache))&&SUCCEEDED(e->CreateNewFrame(&q,0))&&SUCCEEDED(q->Initialize(0))
    &&SUCCEEDED(wic()->CreateBitmapFromMemory(p.w,p.h,GUID_WICPixelFormat32bppBGR,p.w*4,p.w*p.h*4,(BYTE*)p.px.data(),&b))&&SUCCEEDED(q->SetSize(p.w,p.h));GUID g=GUID_WICPixelFormat24bppBGR;ok=ok&&SUCCEEDED(q->SetPixelFormat(&g))&&SUCCEEDED(q->WriteSource(b,0))&&SUCCEEDED(q->Commit())&&SUCCEEDED(e->Commit());
  if(b)b->Release();if(q)q->Release();if(e)e->Release();if(s)s->Release();return ok;}
#endif
// yumusak yeniden boyutlandirma
static void picScale(const Pic&s,int w,int h,vector<u32>&o){o.resize((size_t)w*h);if(s.px.empty())return;vector<float> row; // ucgen cekirdek: iki yana f kadar
  auto wt2=[&](int n,int m,vector<int>&at,vector<float>&wt,int&k){double r=n/(double)m,f=(std::max)(1.,r);k=(int)ceil(2*f)+1;at.assign((size_t)m*k,0);wt.assign((size_t)m*k,0);for(int i=0;i<m;i++){double c=(i+.5)*r-.5,S=0;int a=(int)ceil(c-f);for(int q=0;q<k;q++){double v=(std::max)(0.,1-fabs(a+q-c)/f);at[(size_t)i*k+q]=(std::max)(0,(std::min)(n-1,a+q));wt[(size_t)i*k+q]=(float)v;S+=v;}for(int q=0;q<k;q++)wt[(size_t)i*k+q]/=(float)S;}};
  vector<int> ax,ay;vector<float> wx,wy;int kx,ky;wt2(s.w,w,ax,wx,kx);wt2(s.h,h,ay,wy,ky);row.resize((size_t)s.h*w*3);
  for(int y=0;y<s.h;y++)for(int x=0;x<w;x++){float c[3]={0,0,0};for(int q=0;q<kx;q++){float v=wx[(size_t)x*kx+q];if(v==0)continue;u32 p=s.px[(size_t)y*s.w+ax[(size_t)x*kx+q]];c[0]+=v*(p>>16&255);c[1]+=v*(p>>8&255);c[2]+=v*(p&255);}memcpy(&row[((size_t)y*w+x)*3],c,12);}
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){float c[3]={0,0,0};for(int q=0;q<ky;q++){float v=wy[(size_t)y*ky+q];if(v==0)continue;const float*p=&row[((size_t)ay[(size_t)y*ky+q]*w+x)*3];c[0]+=v*p[0];c[1]+=v*p[1];c[2]+=v*p[2];}o[(size_t)y*w+x]=(u32)(c[0]+.5f)<<16|(u32)(c[1]+.5f)<<8|(u32)(c[2]+.5f);}}
