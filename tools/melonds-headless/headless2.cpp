// Headless melonDS runner: boots an .nds, runs N frames, dumps screens to PPM.
#include "NDS.h"
#include "DSi.h"
#include "NDSCart.h"
#include "Platform.h"
#include "Args.h"
#include "SPI_Firmware.h"
#include "DSi_NAND.h"
#include "FATStorage.h"
#include "GPU_Soft.h"
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <fstream>
#include <vector>
#include <sys/stat.h>
using namespace melonDS;
namespace melonDS::Platform {
static bool g_stop=false;
void SignalStop(StopReason r, void*){ fprintf(stderr,"[stop %d]\n",(int)r); g_stop=true; }
FileHandle* OpenFile(const std::string& path, FileMode mode){
  bool ex = access(path.c_str(),F_OK)==0; const char* m;
  bool rd=mode&FileMode::Read, wr=mode&FileMode::Write;
  if(mode&FileMode::Append) m=rd?"a+b":"ab";
  else if(wr && !rd) m=(mode&FileMode::Preserve && ex)?"r+b":"wb";
  else if(wr && rd) m=((mode&FileMode::Preserve) && ex)?"r+b":"w+b";
  else m="rb";
  if(wr && (mode&FileMode::NoCreate) && !ex) return nullptr;
  FILE* f=fopen(path.c_str(),m); return (FileHandle*)f;
}
FileHandle* OpenLocalFile(const std::string& p, FileMode m){ return OpenFile(p,m); }
std::string GetLocalFilePath(const std::string& f){ return f; }
bool FileExists(const std::string& n){ return access(n.c_str(),F_OK)==0; }
bool LocalFileExists(const std::string& n){ return FileExists(n); }
bool CheckFileWritable(const std::string&){ return true; }
bool CheckLocalFileWritable(const std::string&){ return true; }
bool CloseFile(FileHandle* f){ return fclose((FILE*)f)==0; }
bool IsEndOfFile(FileHandle* f){ return feof((FILE*)f); }
bool FileReadLine(char* s,int c,FileHandle* f){ return fgets(s,c,(FILE*)f)!=nullptr; }
u64 FilePosition(FileHandle* f){ return ftell((FILE*)f); }
bool FileSeek(FileHandle* f,s64 o,FileSeekOrigin org){ int w=org==FileSeekOrigin::Start?SEEK_SET:org==FileSeekOrigin::Current?SEEK_CUR:SEEK_END; return fseek((FILE*)f,o,w)==0; }
void FileRewind(FileHandle* f){ rewind((FILE*)f); }
u64 FileRead(void* d,u64 s,u64 c,FileHandle* f){ return fread(d,s,c,(FILE*)f); }
bool FileFlush(FileHandle* f){ return fflush((FILE*)f)==0; }
u64 FileWrite(const void* d,u64 s,u64 c,FileHandle* f){ return fwrite(d,s,c,(FILE*)f); }
u64 FileWriteFormatted(FileHandle* f,const char* fmt,...){ va_list a; va_start(a,fmt); int r=vfprintf((FILE*)f,fmt,a); va_end(a); return r; }
u64 FileLength(FileHandle* f){ long p=ftell((FILE*)f); fseek((FILE*)f,0,SEEK_END); long l=ftell((FILE*)f); fseek((FILE*)f,p,SEEK_SET); return l; }
void Log(LogLevel lv,const char* fmt,...){ if(lv==LogLevel::Debug && !getenv("MDEBUG")) return; va_list a; va_start(a,fmt); vfprintf(stderr,fmt,a); va_end(a); }
struct Thread{ std::thread t; };
Thread* Thread_Create(std::function<void()> f){ auto* t=new Thread; t->t=std::thread(f); return t; }
void Thread_Free(Thread* t){ if(t->t.joinable()) t->t.detach(); delete t; }
void Thread_Wait(Thread* t){ if(t->t.joinable()) t->t.join(); }
struct Semaphore{ std::mutex m; std::condition_variable cv; int c=0; };
Semaphore* Semaphore_Create(){ return new Semaphore; }
void Semaphore_Free(Semaphore* s){ delete s; }
void Semaphore_Reset(Semaphore* s){ std::lock_guard l(s->m); s->c=0; }
void Semaphore_Wait(Semaphore* s){ std::unique_lock l(s->m); s->cv.wait(l,[&]{return s->c>0;}); s->c--; }
bool Semaphore_TryWait(Semaphore* s,int ms){ std::unique_lock l(s->m); if(!s->cv.wait_for(l,std::chrono::milliseconds(ms),[&]{return s->c>0;})) return false; s->c--; return true; }
void Semaphore_Post(Semaphore* s,int n){ { std::lock_guard l(s->m); s->c+=n; } s->cv.notify_all(); }
struct Mutex{ std::mutex m; };
Mutex* Mutex_Create(){ return new Mutex; }
void Mutex_Free(Mutex* m){ delete m; }
void Mutex_Lock(Mutex* m){ m->m.lock(); }
void Mutex_Unlock(Mutex* m){ m->m.unlock(); }
bool Mutex_TryLock(Mutex* m){ return m->m.try_lock(); }
void Sleep(u64 us){ std::this_thread::sleep_for(std::chrono::microseconds(us)); }
u64 GetMSCount(){ return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
u64 GetUSCount(){ return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
void WriteNDSSave(const u8*,u32,u32,u32,void*){}
void WriteGBASave(const u8*,u32,u32,u32,void*){}
void WriteFirmware(const Firmware&,u32,u32,void*){}
void WriteDateTime(int,int,int,int,int,int,void*){}
void MP_Begin(void*){} void MP_End(void*){}
int MP_SendPacket(u8*,int,u64,void*){return 0;} int MP_RecvPacket(u8*,u64*,void*){return 0;}
int MP_SendCmd(u8*,int,u64,void*){return 0;} int MP_SendReply(u8*,int,u64,u16,void*){return 0;}
int MP_SendAck(u8*,int,u64,void*){return 0;} int MP_RecvHostPacket(u8*,u64*,void*){return 0;}
u16 MP_RecvReplies(u8*,u64,u16,void*){return 0;}
int Net_SendPacket(u8*,int,void*){return 0;} int Net_RecvPacket(u8*,void*){return 0;}
void Camera_Start(int,void*){} void Camera_Stop(int,void*){}
void Camera_CaptureFrame(int,u32* fr,int w,int h,bool,void*){ memset(fr,0,w*h*4); }
void Mic_Start(void*){} void Mic_Stop(void*){} int Mic_ReadInput(s16*,int,void*){return 0;}
AACDecoder* AAC_Init(){return nullptr;} void AAC_DeInit(AACDecoder*){}
bool AAC_Configure(AACDecoder*,int,int){return false;} bool AAC_DecodeFrame(AACDecoder*,const void*,int,void*,int){return false;}
bool Addon_KeyDown(KeyType,void*){return false;} void Addon_RumbleStart(u32,void*){} void Addon_RumbleStop(void*){}
float Addon_MotionQuery(MotionQueryType,void*){return 0;}
DynamicLibrary* DynamicLibrary_Load(const char*){return nullptr;} void DynamicLibrary_Unload(DynamicLibrary*){}
void* DynamicLibrary_LoadFunction(DynamicLibrary*,const char*){return nullptr;}
}
static std::vector<u8> readf(const char* p){ std::ifstream f(p,std::ios::binary); return std::vector<u8>((std::istreambuf_iterator<char>(f)),{}); }
static void dump(const char* path,u32* top,u32* bot){
  FILE* f=fopen(path,"wb"); fprintf(f,"P6\n256 384\n255\n");
  for(int i=0;i<256*384;i++){ u32 p=i<256*192?top[i]:bot[i-256*192]; u8 c[3]={(u8)(p>>16),(u8)(p>>8),(u8)p}; fwrite(c,1,3,f);} fclose(f);
}
// env: MROM, MMODE=ds|dsi, MBIOS9I, MBIOS7I, MFW, MNAND, MSDDIR, MSDIMG, MFRAMES, MSHOTS (comma list), MOUT, MKEYS "frame:mask,..."
#include <unordered_map>
extern bool g_simProfOn; extern std::unordered_map<unsigned long long, unsigned long long> g_simProf;
int main(){
  const char* rom=getenv("MROM"); bool dsi=getenv("MMODE")&&!strcmp(getenv("MMODE"),"dsi");
  auto romd=readf(rom); u32 len=romd.size(); auto buf=std::make_unique<u8[]>(len); memcpy(buf.get(),romd.data(),len);
  NDSCart::NDSCartArgs ca{};
  if(getenv("MDLDI")) ca.SDCard=FATStorageArgs{getenv("MDLDI"),(u64)256*1024*1024,false,getenv("MSDDIR")?std::optional<std::string>(getenv("MSDDIR")):std::nullopt};
  auto cart=NDSCart::ParseROM(std::move(buf),len,nullptr,std::move(ca));
  if(!cart){fprintf(stderr,"bad rom\n");return 1;}
  NDS* nds;
  if(dsi){
    DSiArgs a{};
    a.JIT=std::nullopt;
    auto b9=readf(getenv("MBIOS9I")), b7=readf(getenv("MBIOS7I"));
    a.ARM9iBIOS=std::make_unique<DSiBIOSImage>(); memcpy(a.ARM9iBIOS->data(),b9.data(),DSiBIOSSize);
    a.ARM7iBIOS=std::make_unique<DSiBIOSImage>(); memcpy(a.ARM7iBIOS->data(),b7.data(),DSiBIOSSize);
    auto* fwf=Platform::OpenFile(getenv("MFW"),Platform::FileMode::Read);
    a.Firmware=Firmware(fwf); Platform::CloseFile(fwf);
    if(getenv("MNAND")){
      auto* nf=Platform::OpenFile(getenv("MNAND"),Platform::FileMode::ReadWriteExisting);
      DSi_NAND::NANDImage img(nf,&(*a.ARM7iBIOS)[0x8308]);
      if(!img) fprintf(stderr,"NAND invalid\n"); else a.NANDImage=std::move(img);
    }
    if(getenv("MSDIMG")){
      FATStorageArgs sa{getenv("MSDIMG"),(u64)256*1024*1024,false,getenv("MSDDIR")?std::optional<std::string>(getenv("MSDDIR")):std::nullopt};
      a.DSiSDCard=FATStorage(sa);
    }
    nds=new DSi(std::move(a),nullptr);
  } else {
    NDSArgs a{}; a.JIT=std::nullopt; a.Firmware=Firmware(0);
    nds=new NDS(std::move(a),nullptr);
  }
  nds->SetRenderer(std::make_unique<SoftRenderer>(*nds));
  nds->Reset();
  nds->SetNDSCart(std::move(cart));
  if(dsi) nds->EjectGBACart();
  nds->SetupDirectBoot("game.nds");
  nds->Start();
  int frames=getenv("MFRAMES")?atoi(getenv("MFRAMES")):300;
  std::string shots=getenv("MSHOTS")?getenv("MSHOTS"):""; std::string out=getenv("MOUT")?getenv("MOUT"):"shot";
  std::string keys=getenv("MKEYS")?getenv("MKEYS"):"";
  for(int f=1;f<=frames && !Platform::g_stop;f++){
    u32 mask=0xFFF;
    // keys: "start-end:bit,..."
    size_t p=0; while(p<keys.size()){ size_t e=keys.find(',',p); if(e==std::string::npos) e=keys.size();
      int s,en,b; if(sscanf(keys.substr(p,e-p).c_str(),"%d-%d:%d",&s,&en,&b)==3 && f>=s && f<=en) mask&=~(1u<<b); p=e+1; }
    { static int pf=-1, pt=-1; if(pf<0){ const char* e=getenv("MPROF"); if(e) sscanf(e,"%d-%d",&pf,&pt); else pf=pt=0; }
      g_simProfOn = f>=pf && f<=pt && pt>0; }
    nds->SetKeyMask(mask);
    { const char* tt=getenv("MTOUCH"); bool t=false; int tx=128,ty=96; if(tt){ std::string v=tt; size_t p=0; while(p<v.size()){ size_t e=v.find(',',p); if(e==std::string::npos) e=v.size(); int a,b,x=128,y=96; int nr=sscanf(v.substr(p,e-p).c_str(),"%d-%d@%d:%d",&a,&b,&x,&y); if(nr>=2 && f>=a && f<=b){ t=true; tx=x; ty=y; } p=e+1; } }
      if(t) nds->TouchScreen(tx,ty); else nds->ReleaseScreen(); }
    nds->RunFrame();
    { static FILE* wf=getenv("MWAV")?fopen(getenv("MWAV"),"wb"):nullptr; static s16 ab[8192*2];
      int n; while((n=nds->SPU.ReadOutput(ab,8192))>0) if(wf){ fwrite(ab,4,n,wf); fflush(wf);} }
    if(getenv("MPC")) fprintf(stderr,"pc %d %08x %08x\n",f,nds->ARM9.R[15],nds->ARM9.R[14]);
    { static FILE* hf=getenv("MHASH")?fopen(getenv("MHASH"),"w"):nullptr;
      if(hf){ void *t,*b; nds->GPU.GetFramebuffers(&t,&b); unsigned long long ht=1469598103934665603ull, hb=ht;
        for(int i=0;i<256*192;i++){ ht=(ht^((u32*)t)[i])*1099511628211ull; hb=(hb^((u32*)b)[i])*1099511628211ull; }
        fprintf(hf,"%d %016llx %016llx\n",f,ht,hb); } }
    std::string tag=","+std::to_string(f)+",";
    if((","+shots+",").find(tag)!=std::string::npos || f==frames){
      void *t,*b; nds->GPU.GetFramebuffers(&t,&b);
      char nm[256]; snprintf(nm,sizeof nm,"%s_%05d.ppm",out.c_str(),f); dump(nm,(u32*)t,(u32*)b);
      fprintf(stderr,"frame %d pc9=%08x pc7=%08x\n",f,nds->ARM9.R[15],nds->ARM7.R[15]);
    }
  }
  if(const char* th=getenv("MTHR")){ std::string v=th; size_t p=0; while(p<v.size()){ size_t e=v.find(',',p); if(e==std::string::npos) e=v.size();
      u32 a=strtoul(v.substr(p,e-p).c_str(),0,16); u32 r[28]; for(int i=0;i<28;i++) r[i]=nds->ARM9Read32(a+i*4);
      printf("THR %08x sp=%08x lr=%08x pc=%08x psr=%08x status=%u r0=%08x r1=%08x\n",a,r[13],r[14],r[15],r[16],r[22],r[0],r[1]);
      printf("STK"); for(int i=0;i<256;i++){ u32 w=nds->ARM9Read32(r[13]+i*4); if((w>>24)==0x02 && w<0x020a0000) printf(" %08x",w);} printf("\n");
      p=e+1; } }
  if(const char* o=getenv("MPROFOUT")){ FILE* pf=fopen(o,"w"); for(auto& [k,v]:g_simProf) fprintf(pf,"%08llx %08llx %llu\n",k>>32,k&0xffffffffull,v); fclose(pf); }
  return 0;
}
