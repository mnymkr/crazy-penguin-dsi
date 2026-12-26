// Library classes of the jrt runtime (java.lang, java.util, java.io, MIDP lcdui/rms/media).
#pragma once
#include "jrt.h"
#include "plat.h"
#include <map>

namespace jrt {

#define JRT_CLASS(NAME, BASE)                                                                \
    const char* jclass() const override { return NAME; }                                    \
    bool isA(const char* n) const override { return streq(n, NAME) || BASE::isA(n); }

struct JClass : JObject {
    std::string name;
    JRT_CLASS("java/lang/Class", JObject)
};

struct JStringBuffer : JObject {
    std::u16string s;
    JRT_CLASS("java/lang/StringBuffer", JObject)
    jref toString() override { return jstr(s); }
};

struct JVector : JObject {
    std::vector<jref> v;
    JRT_CLASS("java/util/Vector", JObject)
};

struct JHashtable : JObject {
    std::vector<std::pair<jref, jref>> v;
    JRT_CLASS("java/util/Hashtable", JObject)
};

struct JRandom : JObject {
    int64_t seed = 0;
    JRT_CLASS("java/util/Random", JObject)
    void setSeed(int64_t s) { seed = (s ^ 0x5DEECE66DLL) & ((1LL << 48) - 1); }
    int32_t next(int bits) {
        seed = (seed * 0x5DEECE66DLL + 0xBLL) & ((1LL << 48) - 1);
        return (int32_t)(seed >> (48 - bits));
    }
};

struct JThread : JObject {
    jref runnable;
    JRT_CLASS("java/lang/Thread", JObject)
};

struct JTimerTask : JObject {
    JRT_CLASS("java/util/TimerTask", JObject)
};

struct JPrintStream : JObject {
    JRT_CLASS("java/io/PrintStream", JObject)
};

struct JInputStream : JObject {
    std::vector<uint8_t> data;
    size_t pos = 0, markPos = 0;
    std::string name;   // resource name, used to find pre-rendered audio
    jref inner;         // DataInputStream: the stream it reads from
    JRT_CLASS("java/io/InputStream", JObject)
};

struct JMIDlet : JObject {
    JRT_CLASS("javax/microedition/midlet/MIDlet", JObject)
};

struct JCommand : JObject {
    jref label;
    int32_t type = 1, priority = 0;
    JRT_CLASS("javax/microedition/lcdui/Command", JObject)
};

struct JDisplayable : JObject {
    std::vector<jref> commands;
    jref listener;
    JRT_CLASS("javax/microedition/lcdui/Displayable", JObject)
};

struct JCanvas : JDisplayable {
    JRT_CLASS("javax/microedition/lcdui/Canvas", JDisplayable)
};

struct JGameCanvas : JCanvas {
    JRT_CLASS("javax/microedition/lcdui/game/GameCanvas", JCanvas)
};

struct JDisplay : JObject {
    JRT_CLASS("javax/microedition/lcdui/Display", JObject)
};

// Pixels are DS 15-bit colour (BGR555); bit 15 set = opaque.
struct JImage : JObject {
    int w = 0, h = 0;
    std::vector<uint16_t> px;
    bool mutable_ = false;
    uint32_t ver = 0;            // bumped when a Graphics draws into it (texture copies go stale)
    int8_t opq = -1;             // all pixels opaque: -1 not checked, 0 no, 1 yes (for ver opqVer)
    uint32_t opqVer = 0;
    void* gtex = nullptr;        // GAME_GPU: its texture pieces in VRAM
    JRT_CLASS("javax/microedition/lcdui/Image", JObject)
    ~JImage();
};

JRT_HOT void jrt_spanFill(uint16_t* d, int n, uint16_t col);
struct JGraphics : JObject {
    uint16_t* dst = nullptr;
    int w = 0, h = 0;
    jref target;   // keeps an image target alive
    int cx = 0, cy = 0, cw = 0, ch = 0;
    int tx = 0, ty = 0;
    uint32_t rgb = 0;
    uint16_t col = 0x8000;
    bool gpu = false;            // GAME_GPU: the screen; draws go to the display list (gpu.cpp)
    JImage* timg = nullptr;      // the image it draws into (target), or null for the screen
    void touch() { if (timg) timg->ver++; }
    JRT_CLASS("javax/microedition/lcdui/Graphics", JObject)
    void reset() { cx = 0; cy = 0; cw = w; ch = h; tx = ty = 0; setColor(0); }
    void setColor(uint32_t c);
    void fillRect(int x, int y, int ww, int hh);
    void drawLine(int x1, int y1, int x2, int y2);
    void drawImage(JImage* img, int x, int y, int anchor);
    void plot(int x, int y);
};

struct JPlayer : JObject {
    std::string src;            // resource name it was made from
    std::vector<uint8_t> data;  // MIDI / WAV bytes until loaded by the audio engine
    int handle = -1;            // audio engine sound, -1 = silent (unsupported type, e.g. iMelody vibration)
    int state = 100;
    int loops = 1;
    int volume = 100;           // VolumeControl level 0..100
    JRT_CLASS("javax/microedition/media/Player", JObject)
    ~JPlayer();
};

struct JRecordStore : JObject {
    std::string name;
    int32_t nextId = 1;
    std::map<int32_t, std::vector<uint8_t>> recs;
    bool open = true;
    JRT_CLASS("javax/microedition/rms/RecordStore", JObject)
};

struct JRecordEnumeration : JObject {
    std::vector<int32_t> ids;
    size_t pos = 0;
    jref store;
    JRT_CLASS("javax/microedition/rms/RecordEnumeration", JObject)
};

// ---- runtime services
extern jref g_current;       // current Displayable
extern bool g_repaint;       // repaint pending
void pump(int64_t ms);       // Thread.sleep: paint if needed, run input, wait
uint32_t millis();
bool loadResource(const std::string& name, std::vector<uint8_t>& out);
jref newObject2(const char* cls);   // midp2.cpp
void servicePaint();               // paint now if a repaint is pending (Canvas.serviceRepaints)
void yieldPump();                  // Thread.yield: present a pending frame, keep time moving
void repaintCatchUp();             // Canvas.repaint: show a painted frame that was never presented
JInputStream* istream(const jref& s); // the stream that holds the bytes (unwraps DataInputStream)
jref gameCanvasGraphics();         // GameCanvas.getGraphics: draws straight into the screen buffer
void gameCanvasFlush();            // GameCanvas.flushGraphics: present that buffer

} // namespace jrt
bool jrt_decode_png(const std::vector<uint8_t>& data, jrt::JImage* im);
// software pixel loops (midp2.cpp), also used by gpu.cpp to draw a display list into a buffer
JRT_HOT void jrt_drawRegionRows(uint16_t* dst, int dw, const uint16_t* src, int iw, int sx, int sy, int sw, int sh, int tr,
                                int x, int y, int x0, int y0, int x1, int y1);
JRT_HOT void jrt_spanBlend(uint16_t* d, int n, uint16_t col, int alpha);   // alpha 0..255
JRT_HOT void jrt_fillPoly(jrt::JGraphics* g, const int* xs, const int* ys, int n, uint16_t col, int alpha);
#include "gpu.h"
