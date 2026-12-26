// More library calls (MIDP 2.0 / CLDC 1.1) used by later games: drawRegion, drawRGB, strings, Hashtable,
// boxed numbers, ByteArrayOutputStream, and stubs for networking and SMS (no network on the DSi).
#include <cstring>
#include "midp.h"
#include "plat.h"
#include "game_config.h"
#ifndef GAME_LOGICAL_H
#define GAME_LOGICAL_H GAME_CANVAS_H   // the height the game sees (getHeight, screen clip)
#endif
#ifdef GAME_M3G
#include "m3g.h"
#endif
#include "rt_api.h"
#include "hw_audio.hpp"
#include <cmath>
#include <stdio.h>

using namespace jrt;
int32_t rt_java_lang_String_indexOf__II__I(const jref& self, int32_t ch, int32_t from);
jref rt_javax_microedition_rms_RecordStore_getRecord__I__AB(const jref& self, int32_t id);
#define SELF(T) ((T*)nn(self))

namespace jrt {
struct JBox : JObject {
    int64_t v = 0;
    const char* cls;
    explicit JBox(const char* c) : cls(c) {}
    const char* jclass() const override { return cls; }
    bool isA(const char* n) const override { return streq(n, cls) || JObject::isA(n); }
    int32_t equals(jref o) override { return o && o->isA(cls) && ((JBox*)o.get())->v == v; }
    int32_t hashCode() override { return (int32_t)v; }
    jref toString() override { char b[24]; snprintf(b, sizeof b, "%lld", (long long)v); return jstr(b); }
};
struct JByteArrayOutputStream : JObject {
    std::vector<uint8_t> d;
    JRT_CLASS("java/io/ByteArrayOutputStream", JObject)
};
// SMS: there is no phone network, so a message "sends" and nothing leaves the console.
struct JMessage : JObject {
    jref addr, text;
    JRT_CLASS("javax/wireless/messaging/TextMessage", JObject)
};
struct JTextBox : JObject {
    std::u16string text;
    JRT_CLASS("javax/microedition/lcdui/TextBox", JObject)
};
struct JFont : JObject {
    int32_t face = 0, style = 0, size = 0;
    JRT_CLASS("javax/microedition/lcdui/Font", JObject)
};
struct JLocalDevice : JObject {
    JRT_CLASS("javax/bluetooth/LocalDevice", JObject)
};
struct JMessageConnection : JObject {
    JRT_CLASS("javax/wireless/messaging/MessageConnection", JObject)
};
jref newObject3(const char* cls);
jref newObject2(const char* cls) {
    if (streq(cls, "java/lang/Integer") || streq(cls, "java/lang/Byte") || streq(cls, "java/lang/Short") ||
        streq(cls, "java/lang/Long") || streq(cls, "java/lang/Character") || streq(cls, "java/lang/Boolean"))
        return jref(new JBox(cls));
    if (streq(cls, "java/io/ByteArrayOutputStream")) return jref(new JByteArrayOutputStream());
    if (streq(cls, "javax/microedition/lcdui/TextBox")) return jref(new JTextBox());
    if (streq(cls, "javax/microedition/lcdui/TextField")) return jref(new JTextBox());
    if (streq(cls, "javax/microedition/lcdui/Form")) return jref(new JDisplayable());
    return newObject3(cls);
}
void servicePaint();
}

// ---------------------------------------------------------------- strings
static std::u16string fromUtf8(const uint8_t* p, size_t n) {
    std::u16string s;
    size_t i = 0;
    if (n >= 3 && p[0] == 0xef && p[1] == 0xbb && p[2] == 0xbf) i = 3;   // Java keeps the BOM as U+FEFF
    if (i == 3) s += (char16_t)0xfeff;
    while (i < n) {
        uint8_t c = p[i];
        if (c < 0x80) { s += c; i++; }
        else if ((c & 0xe0) == 0xc0 && i + 1 < n) { s += (char16_t)(((c & 0x1f) << 6) | (p[i + 1] & 0x3f)); i += 2; }
        else if ((c & 0xf0) == 0xe0 && i + 2 < n) { s += (char16_t)(((c & 0x0f) << 12) | ((p[i + 1] & 0x3f) << 6) | (p[i + 2] & 0x3f)); i += 3; }
        else { s += (char16_t)0xfffd; i++; }
    }
    return s;
}
static std::vector<uint8_t> toUtf8(const std::u16string& s) {
    std::vector<uint8_t> o;
    for (char16_t c : s) {
        if (c < 0x80) o.push_back((uint8_t)c);
        else if (c < 0x800) { o.push_back(0xc0 | (c >> 6)); o.push_back(0x80 | (c & 0x3f)); }
        else { o.push_back(0xe0 | (c >> 12)); o.push_back(0x80 | ((c >> 6) & 0x3f)); o.push_back(0x80 | (c & 0x3f)); }
    }
    return o;
}
static bool isUtf8Name(const jref& enc) {
    if (!enc) return false;
    std::string e = utf8(enc);
    for (auto& c : e) c = tolower(c);
    return e == "utf-8" || e == "utf8";
}
static jref bytesToArray(const std::vector<uint8_t>& v) {
    jref a = newArray<int8_t>((int32_t)v.size(), "[B");
    if (!v.empty()) memcpy(adata<int8_t>(a), v.data(), v.size());
    return a;
}
void rt_java_lang_String_init__AB__V(const jref& self, const jref& p0) {
    JArray<int8_t>* a = (JArray<int8_t>*)nn(p0);
    std::u16string s;
    for (int32_t i = 0; i < a->len; i++) s += (char16_t)(uint8_t)a->data[i];
    SELF(JString)->s = s;
}
void rt_java_lang_String_init__ABLjava_lang_String___V(const jref& self, const jref& p0, const jref& enc) {
    JArray<int8_t>* a = (JArray<int8_t>*)nn(p0);
    if (isUtf8Name(enc)) SELF(JString)->s = fromUtf8((const uint8_t*)a->data, a->len);
    else rt_java_lang_String_init__AB__V(self, p0);
}
jref rt_java_lang_String_getBytes____AB(const jref& self) {
    std::vector<uint8_t> v;
    for (char16_t c : SELF(JString)->s) v.push_back((uint8_t)c);
    return bytesToArray(v);
}
jref rt_java_lang_String_getBytes__Ljava_lang_String___AB(const jref& self, const jref& enc) {
    if (isUtf8Name(enc)) return bytesToArray(toUtf8(SELF(JString)->s));
    return rt_java_lang_String_getBytes____AB(self);
}
int32_t rt_java_lang_String_indexOf__I__I(const jref& self, int32_t ch) { return rt_java_lang_String_indexOf__II__I(self, ch, 0); }
int32_t rt_java_lang_String_indexOf__Ljava_lang_String___I(const jref& self, const jref& s) {
    size_t r = SELF(JString)->s.find(sval(s));
    return r == std::u16string::npos ? -1 : (int32_t)r;
}
int32_t rt_java_lang_String_lastIndexOf__I__I(const jref& self, int32_t ch) {
    std::u16string& s = SELF(JString)->s;
    for (size_t i = s.size(); i-- > 0;) if (s[i] == ch) return (int32_t)i;
    return -1;
}
int32_t rt_java_lang_String_startsWith__Ljava_lang_String___Z(const jref& self, const jref& p) {
    std::u16string& s = SELF(JString)->s; std::u16string& q = sval(p);
    return s.size() >= q.size() && s.compare(0, q.size(), q) == 0;
}
jref rt_java_lang_String_substring__II__Ljava_lang_String_(const jref& self, int32_t b, int32_t e) {
    std::u16string& s = SELF(JString)->s;
    if (b < 0 || e > (int32_t)s.size() || b > e) throwNew("java/lang/StringIndexOutOfBoundsException");
    return jstr(s.substr(b, e - b));
}
jref rt_java_lang_String_substring__I__Ljava_lang_String_(const jref& self, int32_t b) {
    return rt_java_lang_String_substring__II__Ljava_lang_String_(self, b, (int32_t)SELF(JString)->s.size());
}
jref rt_java_lang_String_toLowerCase____Ljava_lang_String_(const jref& self) {
    std::u16string s = SELF(JString)->s;
    for (auto& c : s) if (c >= 'A' && c <= 'Z') c += 32;
    return jstr(s);
}
jref rt_java_lang_String_toUpperCase____Ljava_lang_String_(const jref& self) {
    std::u16string s = SELF(JString)->s;
    for (auto& c : s) if (c >= 'a' && c <= 'z') c -= 32;
    return jstr(s);
}
jref rt_java_lang_String_trim____Ljava_lang_String_(const jref& self) {
    std::u16string& s = SELF(JString)->s;
    size_t b = 0, e = s.size();
    while (b < e && s[b] <= ' ') b++;
    while (e > b && s[e - 1] <= ' ') e--;
    if (b == 0 && e == s.size()) return self;
    return jstr(s.substr(b, e - b));
}
jref rt_java_lang_String_valueOf__I__Ljava_lang_String_(int32_t v) { char b[16]; snprintf(b, sizeof b, "%ld", (long)v); return jstr(b); }
static void sbAppendAscii(const jref& self, const char* b) { for (const char* c = b; *c; c++) SELF(JStringBuffer)->s += (char16_t)*c; }
jref rt_java_lang_StringBuffer_append__C__Ljava_lang_StringBuffer_(const jref& self, int32_t c) { SELF(JStringBuffer)->s += (char16_t)c; return self; }
jref rt_java_lang_StringBuffer_append__J__Ljava_lang_StringBuffer_(const jref& self, int64_t v) { char b[24]; snprintf(b, sizeof b, "%lld", (long long)v); sbAppendAscii(self, b); return self; }
jref rt_java_lang_StringBuffer_append__Z__Ljava_lang_StringBuffer_(const jref& self, int32_t v) { sbAppendAscii(self, v ? "true" : "false"); return self; }
jref rt_java_lang_StringBuffer_append__Ljava_lang_Object___Ljava_lang_StringBuffer_(const jref& self, const jref& o) {
    if (!o) { sbAppendAscii(self, "null"); return self; }
    jref s = o->toString();
    SELF(JStringBuffer)->s += sval(s);
    return self;
}
jref rt_java_lang_Object_toString____Ljava_lang_String_(const jref& self) { return nn(self)->toString(); }

// ---------------------------------------------------------------- numbers, math, system
void rt_java_lang_Integer_init__I__V(const jref& self, int32_t v) { SELF(JBox)->v = v; }
int32_t rt_java_lang_Integer_intValue____I(const jref& self) { return (int32_t)SELF(JBox)->v; }
void rt_java_lang_Byte_init__B__V(const jref& self, int32_t v) { SELF(JBox)->v = (int8_t)v; }
int32_t rt_java_lang_Byte_byteValue____B(const jref& self) { return (int8_t)SELF(JBox)->v; }
int32_t rt_java_lang_Integer_parseInt__Ljava_lang_String___I(const jref& s) {
    std::u16string& t = sval(s);
    if (t.empty()) throwNew("java/lang/NumberFormatException");
    size_t i = 0; bool neg = false;
    if (t[0] == '-' || t[0] == '+') { neg = t[0] == '-'; i = 1; if (t.size() == 1) throwNew("java/lang/NumberFormatException"); }
    int64_t v = 0;
    for (; i < t.size(); i++) {
        if (t[i] < '0' || t[i] > '9') throwNew("java/lang/NumberFormatException");
        v = v * 10 + (t[i] - '0');
        if (v > 2147483648LL) throwNew("java/lang/NumberFormatException");
    }
    if (neg) v = -v;
    if (v > INT32_MAX) throwNew("java/lang/NumberFormatException");
    return (int32_t)v;
}
jref rt_java_lang_Integer_toHexString__I__Ljava_lang_String_(int32_t v) { char b[16]; snprintf(b, sizeof b, "%lx", (unsigned long)(uint32_t)v); return jstr(b); }
int32_t rt_java_lang_Math_max__II__I(int32_t a, int32_t b) { return a > b ? a : b; }
int32_t rt_java_lang_Math_min__II__I(int32_t a, int32_t b) { return a < b ? a : b; }
double rt_java_lang_Math_abs__D__D(double a) { return a < 0 ? -a : a; }
double rt_java_lang_Math_sin__D__D(double a) { return sin(a); }
double rt_java_lang_Math_cos__D__D(double a) { return cos(a); }
double rt_java_lang_Math_sqrt__D__D(double a) { return sqrt(a); }
double rt_java_lang_Math_toDegrees__D__D(double a) { return a * 180.0 / 3.14159265358979323846; }
double rt_java_lang_Math_toRadians__D__D(double a) { return a / 180.0 * 3.14159265358979323846; }
jref rt_java_lang_System_getProperty__Ljava_lang_String___Ljava_lang_String_(const jref& k) {
    std::string n = utf8(k);
    if (n == "microedition.platform") return jstr("DSi");
    if (n == "microedition.encoding") return jstr("UTF-8");
    if (n == "microedition.locale") return jstr("en-US");
    return jref();
}
jref rt_java_lang_Class_forName__Ljava_lang_String___Ljava_lang_Class_(const jref& n) {
    std::string s = utf8(n);
    // Game classes (the obfuscated jar's own, used for X.class literals) exist; phone-specific APIs don't.
    if (s.compare(0, 4, "com.") && s.compare(0, 5, "java.") && s.compare(0, 6, "javax.")) {
        for (auto& c : s) if (c == '.') c = '/';
        return classObject(s.c_str());
    }
    throwNew("java/lang/ClassNotFoundException", s.c_str());
}
static jref throwableMsg(const jref& self) {
    JObject* o = nn(self);
    JThrowable* t = dynamic_cast<JThrowable*>(o);
    return t ? jstr(t->msg) : jref();
}
jref rt_java_lang_ClassNotFoundException_getMessage____Ljava_lang_String_(const jref& self) { return throwableMsg(self); }
static void setMsg(const jref& self, const jref& m) {
    JThrowable* t = dynamic_cast<JThrowable*>(nn(self));
    if (t) t->msg = m ? sval(m) : std::u16string();
}
void rt_java_lang_NoClassDefFoundError_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
void rt_java_lang_RuntimeException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
static void trace(const jref& self) {
    JThrowable* t = dynamic_cast<JThrowable*>(nn(self));
    std::string m = std::string("exception: ") + self->jclass();
    if (t) { m += " "; for (char16_t c : t->msg) m += c < 128 ? (char)c : '?'; }
    plat_log(m.c_str());
}
void rt_java_lang_Throwable_printStackTrace____V(const jref& self) { trace(self); }
void rt_java_lang_Exception_printStackTrace____V(const jref& self) { trace(self); }
void rt_java_io_IOException_printStackTrace____V(const jref& self) { trace(self); }
void rt_java_io_UnsupportedEncodingException_printStackTrace____V(const jref& self) { trace(self); }
void rt_javax_microedition_io_ConnectionNotFoundException_printStackTrace____V(const jref& self) { trace(self); }
void rt_javax_microedition_media_MediaException_printStackTrace____V(const jref& self) { trace(self); }
void rt_java_lang_Thread_init____V(const jref& self) {}

// ---------------------------------------------------------------- collections
static bool keyEq(const jref& a, const jref& b) { return a.get() == b.get() || (a && a->equals(b)); }
void rt_java_util_Hashtable_init____V(const jref& self) {}
void rt_java_util_Hashtable_clear____V(const jref& self) { SELF(JHashtable)->v.clear(); }
jref rt_java_util_Hashtable_get__Ljava_lang_Object___Ljava_lang_Object_(const jref& self, const jref& k) {
    nn(k);
    for (auto& e : SELF(JHashtable)->v) if (keyEq(k, e.first)) return e.second;
    return jref();
}
jref rt_java_util_Hashtable_put__Ljava_lang_Object_Ljava_lang_Object___Ljava_lang_Object_(const jref& self, const jref& k, const jref& val) {
    nn(k); nn(val);
    for (auto& e : SELF(JHashtable)->v) if (keyEq(k, e.first)) { jref old = e.second; e.second = val; return old; }
    SELF(JHashtable)->v.push_back({k, val});
    return jref();
}
jref rt_java_util_Hashtable_remove__Ljava_lang_Object___Ljava_lang_Object_(const jref& self, const jref& k) {
    auto& v = SELF(JHashtable)->v;
    for (size_t i = 0; i < v.size(); i++) if (keyEq(k, v[i].first)) { jref old = v[i].second; v.erase(v.begin() + i); return old; }
    return jref();
}
int32_t rt_java_util_Random_nextInt__I__I(const jref& self, int32_t n) {
    if (n <= 0) throwNew("java/lang/IllegalArgumentException");
    JRandom* r = SELF(JRandom);
    if ((n & -n) == n) return (int32_t)(((int64_t)n * (int64_t)r->next(31)) >> 31);
    int32_t bits, val;
    do { bits = r->next(31); val = bits % n; } while (bits - val + (n - 1) < 0);
    return val;
}
jref rt_java_util_Vector_firstElement____Ljava_lang_Object_(const jref& self) {
    auto& v = SELF(JVector)->v;
    if (v.empty()) throwNew("java/util/NoSuchElementException");
    return v[0];
}
int32_t rt_java_util_Vector_isEmpty____Z(const jref& self) { return SELF(JVector)->v.empty(); }
int32_t rt_java_util_Vector_removeElement__Ljava_lang_Object___Z(const jref& self, const jref& o) {
    auto& v = SELF(JVector)->v;
    for (size_t i = 0; i < v.size(); i++) if (keyEq(o, v[i])) { v.erase(v.begin() + i); return 1; }
    return 0;
}

// ---------------------------------------------------------------- io
void rt_java_io_ByteArrayOutputStream_init____V(const jref& self) {}
void rt_java_io_ByteArrayOutputStream_close____V(const jref& self) {}
void rt_java_io_ByteArrayOutputStream_write__I__V(const jref& self, int32_t b) { SELF(JByteArrayOutputStream)->d.push_back((uint8_t)b); }
jref rt_java_io_ByteArrayOutputStream_toByteArray____AB(const jref& self) { return bytesToArray(SELF(JByteArrayOutputStream)->d); }

// ---------------------------------------------------------------- network: none on the DSi
static jref noNet(const jref& url) {
    std::string u = url ? utf8(url) : "";
    if (u.compare(0, 6, "sms://") == 0) return jref(new JMessageConnection());
    throwNew("javax/microedition/io/ConnectionNotFoundException", "no network");
}
jref rt_javax_microedition_io_Connector_open__Ljava_lang_String___Ljavax_microedition_io_Connection_(const jref& u) { return noNet(u); }
jref rt_javax_microedition_io_Connector_open__Ljava_lang_String_I__Ljavax_microedition_io_Connection_(const jref& u, int32_t) { return noNet(u); }
jref rt_javax_microedition_io_Connector_open__Ljava_lang_String_IZ__Ljavax_microedition_io_Connection_(const jref& u, int32_t, int32_t) { return noNet(u); }
jref rt_javax_microedition_io_Connector_openInputStream__Ljava_lang_String___Ljava_io_InputStream_(const jref&) { throwNew("javax/microedition/io/ConnectionNotFoundException", "no network"); }
jref rt_javax_microedition_io_Connector_openOutputStream__Ljava_lang_String___Ljava_io_OutputStream_(const jref&) { throwNew("javax/microedition/io/ConnectionNotFoundException", "no network"); }
jref rt_javax_microedition_io_Connector_openDataInputStream__Ljava_lang_String___Ljava_io_DataInputStream_(const jref&) { throwNew("javax/microedition/io/ConnectionNotFoundException", "no network"); }
jref rt_javax_microedition_io_Connector_openDataOutputStream__Ljava_lang_String___Ljava_io_DataOutputStream_(const jref&) { throwNew("javax/microedition/io/ConnectionNotFoundException", "no network"); }
void rt_javax_microedition_io_HttpConnection_close____V(const jref& self) { nn(self); }
int32_t rt_javax_microedition_io_HttpConnection_getResponseCode____I(const jref& self) { nn(self); throwNew("java/io/IOException", "no network"); }
jref rt_javax_microedition_io_HttpConnection_openInputStream____Ljava_io_InputStream_(const jref& self) { nn(self); throwNew("java/io/IOException", "no network"); }
void rt_javax_microedition_io_HttpConnection_setRequestProperty__Ljava_lang_String_Ljava_lang_String___V(const jref& self, const jref&, const jref&) { nn(self); throwNew("java/io/IOException", "no network"); }
void rt_javax_wireless_messaging_MessageConnection_close____V(const jref& self) { nn(self); }
jref rt_javax_wireless_messaging_MessageConnection_newMessage__Ljava_lang_String___Ljavax_wireless_messaging_Message_(const jref& self, const jref&) { nn(self); return jref(new JMessage()); }
jref rt_javax_wireless_messaging_MessageConnection_newMessage__Ljava_lang_String_Ljava_lang_String___Ljavax_wireless_messaging_Message_(const jref& self, const jref&, const jref& a) {
    nn(self); JMessage* m = new JMessage(); m->addr = a; return jref(m);
}
int32_t rt_javax_wireless_messaging_MessageConnection_numberOfSegments__Ljavax_wireless_messaging_Message___I(const jref& self, const jref&) { nn(self); return 1; }
jref rt_javax_wireless_messaging_MessageConnection_receive____Ljavax_wireless_messaging_Message_(const jref& self) { nn(self); throwNew("java/io/IOException", "no network"); }
void rt_javax_wireless_messaging_MessageConnection_send__Ljavax_wireless_messaging_Message___V(const jref& self, const jref& m) { nn(self); nn(m); plat_log("SMS: not sent (no phone network)"); }
void rt_javax_wireless_messaging_MessageConnection_setMessageListener__Ljavax_wireless_messaging_MessageListener___V(const jref& self, const jref&) { nn(self); }
jref rt_javax_wireless_messaging_Message_getAddress____Ljava_lang_String_(const jref& self) { return SELF(JMessage)->addr; }
void rt_javax_wireless_messaging_TextMessage_setAddress__Ljava_lang_String___V(const jref& self, const jref& a) { SELF(JMessage)->addr = a; }
void rt_javax_wireless_messaging_TextMessage_setPayloadText__Ljava_lang_String___V(const jref& self, const jref& t) { SELF(JMessage)->text = t; }
jref rt_javax_microedition_midlet_MIDlet_getAppProperty__Ljava_lang_String___Ljava_lang_String_(const jref& self, const jref& k) {
    std::string n = utf8(k);
    for (const JrtAppProp& p : kAppProps) if (n == p.key) return jstr(p.value);
    return jref();
}
int32_t rt_javax_microedition_midlet_MIDlet_platformRequest__Ljava_lang_String___Z(const jref& self, const jref& u) { return 0; }

// ---------------------------------------------------------------- canvas
int32_t rt_javax_microedition_lcdui_Canvas_getWidth____I(const jref& self) { return GAME_CANVAS_W; }
int32_t rt_javax_microedition_lcdui_Canvas_getHeight____I(const jref& self) { return GAME_LOGICAL_H; }
int32_t rt_javax_microedition_lcdui_Canvas_hasPointerEvents____Z(const jref& self) { return 0; }
void rt_javax_microedition_lcdui_Canvas_setFullScreenMode__Z__V(const jref& self, int32_t) {}
void rt_javax_microedition_lcdui_Canvas_serviceRepaints____V(const jref& self) { servicePaint(); }
int32_t rt_javax_microedition_lcdui_Canvas_getKeyCode__I__I(const jref& self, int32_t a) {
    switch (a) { case 1: return -1; case 6: return -2; case 2: return -3; case 5: return -4; case 8: return -5;
                 case 9: return '1'; case 10: return '3'; case 11: return '7'; case 12: return '9'; }
    throwNew("java/lang/IllegalArgumentException");
}
jref rt_javax_microedition_lcdui_Canvas_getKeyName__I__Ljava_lang_String_(const jref& self, int32_t k) {
    char b[16];
    if (k > 0) snprintf(b, sizeof b, "%c", (char)k); else snprintf(b, sizeof b, "KEY%ld", (long)k);
    return jstr(b);
}

// ---------------------------------------------------------------- graphics
static inline uint16_t rgb555(uint32_t rgb) {
    return 0x8000 | ((rgb >> 19) & 0x1f) | (((rgb >> 11) & 0x1f) << 5) | (((rgb >> 3) & 0x1f) << 10);
}
int32_t rt_javax_microedition_lcdui_Graphics_getClipX____I(const jref& self) { JGraphics* g = SELF(JGraphics); return g->cx - g->tx; }
int32_t rt_javax_microedition_lcdui_Graphics_getClipY____I(const jref& self) { JGraphics* g = SELF(JGraphics); return g->cy - g->ty; }
int32_t rt_javax_microedition_lcdui_Graphics_getClipWidth____I(const jref& self) { return SELF(JGraphics)->cw; }
int32_t rt_javax_microedition_lcdui_Graphics_getClipHeight____I(const jref& self) { return SELF(JGraphics)->ch; }
void rt_javax_microedition_lcdui_Graphics_drawRect__IIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h) {
    JGraphics* g = SELF(JGraphics);
    if (w < 0 || h < 0) return;
    g->fillRect(x, y, w + 1, 1); g->fillRect(x, y + h, w + 1, 1);
    g->fillRect(x, y + 1, 1, h - 1 > 0 ? h - 1 : 0); g->fillRect(x + w, y + 1, 1, h - 1 > 0 ? h - 1 : 0);
}
void rt_javax_microedition_lcdui_Graphics_fillRoundRect__IIIIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h, int32_t aw, int32_t ah) {
    JGraphics* g = SELF(JGraphics);
    if (w <= 0 || h <= 0) return;
    int rx = aw / 2, ry = ah / 2;
    if (rx > w / 2) rx = w / 2;
    if (ry > h / 2) ry = h / 2;
    for (int r = 0; r < h; r++) {
        int inset = 0;
        int dy = r < ry ? ry - r : (r >= h - ry ? r - (h - ry - 1) : 0);
        if (dy > 0 && ry > 0) {
            double t = 1.0 - (double)(dy * dy) / (ry * ry);
            inset = rx - (int)(rx * sqrt(t > 0 ? t : 0) + 0.5);
        }
        g->fillRect(x + inset, y + r, w - 2 * inset, 1);
    }
}
void rt_javax_microedition_lcdui_Graphics_drawRoundRect__IIIIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h, int32_t aw, int32_t ah) {
    JGraphics* g = SELF(JGraphics);
    if (w < 0 || h < 0) return;
    int rx = aw / 2, ry = ah / 2;
    if (rx > w / 2) rx = w / 2;
    if (ry > h / 2) ry = h / 2;
    g->fillRect(x + rx, y, w - 2 * rx + 1, 1); g->fillRect(x + rx, y + h, w - 2 * rx + 1, 1);
    g->fillRect(x, y + ry, 1, h - 2 * ry + 1); g->fillRect(x + w, y + ry, 1, h - 2 * ry + 1);
    if (rx > 0 && ry > 0) {
        int px = -1, py = -1;
        for (int i = 0; i <= 32; i++) {
            double a = i * (3.14159265358979 / 2) / 32;
            int ox = (int)(rx - rx * cos(a) + 0.5), oy = (int)(ry - ry * sin(a) + 0.5);
            if (ox == px && oy == py) continue;
            px = ox; py = oy;
            g->fillRect(x + ox, y + oy, 1, 1); g->fillRect(x + w - ox, y + oy, 1, 1);
            g->fillRect(x + ox, y + h - oy, 1, 1); g->fillRect(x + w - ox, y + h - oy, 1, 1);
        }
    }
}
void rt_javax_microedition_lcdui_Graphics_drawRGB__AIIIIIIIZ__V(const jref& self, const jref& arr, int32_t off, int32_t scan, int32_t x, int32_t y, int32_t w, int32_t h, int32_t alpha) { JPROF(JP_RGB);
    JGraphics* g = SELF(JGraphics);
    int32_t* src = adata<int32_t>(arr);
    int32_t n = alen(arr);
    x += g->tx; y += g->ty;
#ifdef GAME_GPU
    if (g->gpu) {
        // copy the pixels into an image of their own and draw that; per-pixel alpha becomes on/off,
        // with the alpha of the translucent pixels (when they all share one) on the whole picture
        if (w <= 0 || h <= 0) return;
        int x0 = x > g->cx ? x : g->cx, y0 = y > g->cy ? y : g->cy;
        int x1 = x + w < g->cx + g->cw ? x + w : g->cx + g->cw, y1 = y + h < g->cy + g->ch ? y + h : g->cy + g->ch;
        if (x1 <= x0 || y1 <= y0) return;
        if (!alpha) {   // opaque pixels: one pass, bounds checked per row
            // the picture is kept for the next call of the same size once the 3D engine is done with
            // it (only this pool holds it), so a full-screen picture each frame isn't allocated anew
            static jref pool[4];
            JImage* im = nullptr; jref keep;
            for (auto& e : pool) if (e && e->rc == 1 && ((JImage*)e.get())->w == w && ((JImage*)e.get())->h == h) { im = (JImage*)e.get(); im->ver++; break; }
            if (!im) {
                im = new JImage(); im->w = w; im->h = h; im->px.resize(w * h);
                int k = 0; for (int i = 0; i < 4; i++) if (!pool[i] || pool[i]->rc == 1) { k = i; break; }
                pool[k] = jref(im);
            }
            keep = jref(im);
            if (off < 0 || scan < w) throwIndex(off);
            if (off + (h - 1) * scan + w > n) throwIndex(off + (h - 1) * scan + w - 1);
            uint32_t last = 0; uint16_t lc = rgb555(0);   // runs of one colour are common: convert once
            for (int r = 0; r < h; r++) {
                const uint32_t* s = (const uint32_t*)src + off + r * scan;
                uint16_t* d = im->px.data() + r * w;
                int c = 0;
                if (((uintptr_t)d & 2) && w > 0) { uint32_t p = s[0]; if (p != last) { last = p; lc = rgb555(p); } d[0] = lc; c = 1; }
                // two pixels per 32-bit store: the picture is in main memory, where each store costs a bus trip
                for (; c + 1 < w; c += 2) {
                    uint32_t p = s[c], q = s[c + 1];
                    if (p != last) { last = p; lc = rgb555(p); }
                    uint32_t lo = lc;
                    if (q != last) { last = q; lc = rgb555(q); }
                    *(uint32_t*)(d + c) = lo | ((uint32_t)lc << 16);
                }
                if (c < w) { uint32_t p = s[c]; if (p != last) { last = p; lc = rgb555(p); } d[c] = lc; }
            }
            im->opq = 1;
            gpu_set_opaque(im);
            gpu_blit(im, 0, 0, w, h, 0, x, y, x0, y0, x1, y1, 255);
            return;
        }
        JImage* im = new JImage(); jref keep(im);
        im->w = w; im->h = h; im->px.resize(w * h);
        int shared = -1;   // alpha of the translucent pixels: -1 none, 256 several
        for (int r = 0; r < h; r++)
            for (int c = 0; c < w; c++) {
                int32_t i = off + r * scan + c;
                if (i < 0 || i >= n) throwIndex(i);
                uint32_t a = alpha ? (uint32_t)src[i] >> 24 : 255;
                if (a > 0 && a < 250) shared = (shared == -1 || shared == (int)a) ? (int)a : 256;
            }
        bool one = shared > 0 && shared < 256;
        JImage* op = nullptr; jref keepOp;   // with one shared alpha: the fully opaque pixels go in a second picture
        for (int r = 0; r < h; r++)
            for (int c = 0; c < w; c++) {
                uint32_t p = (uint32_t)src[off + r * scan + c], a = alpha ? p >> 24 : 255;
                if (one && a >= 250) {
                    if (!op) { op = new JImage(); keepOp = jref(op); op->w = w; op->h = h; op->px.assign(w * h, 0); }
                    op->px[r * w + c] = rgb555(p); im->px[r * w + c] = 0; continue;
                }
                im->px[r * w + c] = (one ? a > 0 : a >= 128) ? rgb555(p) : 0;
            }
        gpu_blit(im, 0, 0, w, h, 0, x, y, x0, y0, x1, y1, one ? shared : 255);
        if (op) gpu_blit(op, 0, 0, w, h, 0, x, y, x0, y0, x1, y1, 255);
        return;
    }
#endif
    g->touch();
    // the clip is applied to whole rows (not tested per pixel), and opaque pixels are converted in
    // one tight loop
    int c0 = g->cx - x > 0 ? g->cx - x : 0, c1 = g->cx + g->cw - x < w ? g->cx + g->cw - x : w;
    int r0 = g->cy - y > 0 ? g->cy - y : 0, r1 = g->cy + g->ch - y < h ? g->cy + g->ch - y : h;
    if (c1 <= c0 || r1 <= r0) return;
    uint32_t last = 0; uint16_t lc = rgb555(0);
    for (int r = r0; r < r1; r++) {
        int32_t base = off + r * scan;
        if (base + c0 < 0) throwIndex(base + c0);
        if (base + c1 > n) throwIndex(base + c0 >= n ? base + c0 : n);
        const uint32_t* s = (const uint32_t*)src + base;
        uint16_t* d = g->dst + (y + r) * g->w + x;
        if (!alpha) {
            for (int c = c0; c < c1; c++) { uint32_t p = s[c]; if (p != last) { last = p; lc = rgb555(p); } d[c] = lc; }
            continue;
        }
        for (int c = c0; c < c1; c++) {
            uint32_t p = s[c], a = p >> 24;
            if (a == 0) continue;
            if (a >= 250) { if (p != last) { last = p; lc = rgb555(p); } d[c] = lc; continue; }
            uint16_t q = d[c];
            int dr = (q & 0x1f) << 3, dg = ((q >> 5) & 0x1f) << 3, db = ((q >> 10) & 0x1f) << 3;
            int sr = (p >> 16) & 0xff, sg = (p >> 8) & 0xff, sb = p & 0xff;
            int rr = (sr * a + dr * (255 - a)) / 255, gg = (sg * a + dg * (255 - a)) / 255, bb = (sb * a + db * (255 - a)) / 255;
            d[c] = rgb555((rr << 16) | (gg << 8) | bb);
        }
    }
}
// drawRegion: TRANS_NONE 0, MIRROR_ROT180 1, MIRROR 2, ROT180 3, MIRROR_ROT270 4, ROT90 5, ROT270 6, MIRROR_ROT90 7
// The pixel loops of drawRegion; plain and mirrored copies (most calls) without per-pixel transforms.
JRT_HOT void jrt_drawRegionRows(uint16_t* dst, int dw, const uint16_t* src, int iw, int sx, int sy, int sw, int sh, int tr,
                                   int x, int y, int x0, int y0, int x1, int y1) {
    if (tr == 0 || tr == 2 || tr == 1 || tr == 3) {
        for (int yy = y0; yy < y1; yy++) {
            int v = yy - y, py = (tr == 1 || tr == 3) ? sh - 1 - v : v;
            const uint16_t* srow = src + (sy + py) * iw + sx;
            uint16_t* d = dst + yy * dw;
            if (tr == 0 || tr == 1) {
                const uint16_t* s = srow + (x0 - x);
                for (int xx = x0; xx < x1; xx++) { uint16_t c = *s++; if (c & 0x8000) d[xx] = c; }
            } else {
                const uint16_t* s = srow + (sw - 1 - (x0 - x));
                for (int xx = x0; xx < x1; xx++) { uint16_t c = *s--; if (c & 0x8000) d[xx] = c; }
            }
        }
        return;
    }
    for (int yy = y0; yy < y1; yy++) {
        int v = yy - y;
        uint16_t* d = dst + yy * dw;
        for (int xx = x0; xx < x1; xx++) {
            int u = xx - x, px, py;
            switch (tr) {
            case 5: px = v; py = sh - 1 - u; break;
            case 6: px = sw - 1 - v; py = u; break;
            case 4: px = sw - 1 - v; py = sh - 1 - u; break;
            default: px = v; py = u; break;   // 7
            }
            uint16_t c = src[(sy + py) * iw + sx + px];
            if (c & 0x8000) d[xx] = c;
        }
    }
}
void rt_javax_microedition_lcdui_Graphics_drawRegion__Ljavax_microedition_lcdui_Image_IIIIIIII__V(const jref& self, const jref& image,
        int32_t sx, int32_t sy, int32_t sw, int32_t sh, int32_t tr, int32_t x, int32_t y, int32_t anchor) { JPROF(JP_REGION);
    JGraphics* g = SELF(JGraphics);
    JImage* im = (JImage*)nn(image);
    if (sx < 0 || sy < 0 || sw < 0 || sh < 0 || sx + sw > im->w || sy + sh > im->h || tr < 0 || tr > 7) {
#ifdef JRT_NPEADDR
        printf("drawRegion %d,%d %dx%d of %dx%d from %p\n", (int)sx, (int)sy, (int)sw, (int)sh, im->w, im->h, __builtin_return_address(0));
#endif
        throwNew("java/lang/IllegalArgumentException");
    }
    bool swap = tr >= 4;
    int dw = swap ? sh : sw, dh = swap ? sw : sh;
    if (anchor == 0) anchor = 20;
    if (anchor & 1) x -= dw / 2; else if (anchor & 8) x -= dw;
    if (anchor & 2) y -= dh / 2; else if (anchor & 32) y -= dh;
    x += g->tx; y += g->ty;
    int x0 = x > g->cx ? x : g->cx, y0 = y > g->cy ? y : g->cy;
    int x1 = x + dw < g->cx + g->cw ? x + dw : g->cx + g->cw;
    int y1 = y + dh < g->cy + g->ch ? y + dh : g->cy + g->ch;
    if (x1 <= x0 || y1 <= y0) return;
#ifdef GAME_GPU
    if (g->gpu) { gpu_blit(im, sx, sy, sw, sh, tr, x, y, x0, y0, x1, y1, 255); return; }
#endif
    g->touch();
    jrt_drawRegionRows(g->dst, g->w, im->px.data(), im->w, sx, sy, sw, sh, tr, x, y, x0, y0, x1, y1);
}
// Built-in 5x7 font for the few drawString calls (the game draws its text with its own bitmap fonts).
static const uint8_t kFont5x7[96][5] = {
#include "font5x7.inc"
};
void rt_javax_microedition_lcdui_Graphics_drawString__Ljava_lang_String_III__V(const jref& self, const jref& str, int32_t x, int32_t y, int32_t anchor) { JPROF(JP_TEXT);
    JGraphics* g = SELF(JGraphics);
    std::u16string& s = sval(str);
    int w = (int)s.size() * 6, h = 8;
    if (anchor == 0) anchor = 20;
    if (anchor & 1) x -= w / 2; else if (anchor & 8) x -= w;
    if (anchor & 32) y -= h; else if (anchor & 64) y -= 7;
    for (size_t i = 0; i < s.size(); i++) {
        char16_t c = s[i];
        if (c == 0x2018 || c == 0x2019 || c == 0xB4) c = '\'';
        else if (c == 0x201C || c == 0x201D) c = '"';
        else if (c == 0x2013 || c == 0x2014) c = '-';
        else if (c == 0xA0) c = ' ';
        else if (c >= 0xC0 && c <= 0xFF) c = (char16_t)"AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty"[c - 0xC0];
        if (c < 32 || c > 127) c = '?';
        const uint8_t* gl = kFont5x7[c - 32];
        for (int cx = 0; cx < 5; cx++)
            for (int cy = 0; cy < 7; cy++)
                if (gl[cx] >> cy & 1) g->fillRect(x + (int)i * 6 + cx, y + cy, 1, 1);
    }
}
jref rt_javax_microedition_lcdui_Image_createImage__ABII__Ljavax_microedition_lcdui_Image_(const jref& data, int32_t off, int32_t len) {
    JArray<int8_t>* a = (JArray<int8_t>*)nn(data);
    if (off < 0 || len < 0 || off + len > a->len) throwIndex(off + len);
    std::vector<uint8_t> v((uint8_t*)a->data + off, (uint8_t*)a->data + off + len);
    JImage* im = new JImage();
    jref r(im);
    if (!jrt_decode_png(v, im)) throwNew("java/lang/IllegalArgumentException", "bad image");
    return r;
}
int32_t rt_javax_microedition_lcdui_Image_getWidth____I(const jref& self) { return SELF(JImage)->w; }
int32_t rt_javax_microedition_lcdui_Image_getHeight____I(const jref& self) { return SELF(JImage)->h; }

// ---------------------------------------------------------------- media extras
void rt_javax_microedition_media_Player_close____V(const jref& self) {
    JPlayer* p = SELF(JPlayer);
    if (p->handle >= 0 && plat_audio()) plat_audio()->stop(p->handle);
    p->state = 0;
}
void rt_javax_microedition_media_Player_deallocate____V(const jref& self) {
    JPlayer* p = SELF(JPlayer);
    if (p->handle >= 0 && plat_audio()) plat_audio()->stop(p->handle);
    if (p->state > 200) p->state = 200;
}
// Player.getControl("VolumeControl"): a control that sets the player's volume (0..100)
struct JVolumeControl : JObject {
    jref player;
    JRT_CLASS("javax/microedition/media/control/VolumeControl", JObject)
};
jref rt_javax_microedition_media_Player_getControl__Ljava_lang_String___Ljavax_microedition_media_Control_(const jref& self, const jref& n) {
    nn(self);
    std::u16string& name = sval(n);
    if (name.find(u"VolumeControl") == std::u16string::npos) return jref();
    JVolumeControl* c = new JVolumeControl();
    jref r(c);
    c->player = self;
    return r;
}
int32_t rt_javax_microedition_media_control_VolumeControl_setLevel__I__I(const jref& self, int32_t l) {
    JVolumeControl* c = (JVolumeControl*)nn(self);
    if (l < 0) l = 0;
    if (l > 100) l = 100;
    JPlayer* p = (JPlayer*)c->player.get();
    if (p) {
        p->volume = l;
        if (p->handle >= 0 && plat_audio()) plat_audio()->set_volume(p->handle, MUSIC_VOLUME * l / 100);
    }
    return l;
}

// ---------------------------------------------------------------- rms extras
int32_t rt_javax_microedition_rms_RecordStore_getRecord__IABI__I(const jref& self, int32_t id, const jref& buf, int32_t off) {
    jref r = rt_javax_microedition_rms_RecordStore_getRecord__I__AB(self, id);
    if (!r) return 0;
    int32_t n = alen(r);
    JArray<int8_t>* b = (JArray<int8_t>*)nn(buf);
    if (off < 0 || off + n > b->len) throwIndex(off + n);
    memcpy(b->data + off, adata<int8_t>(r), n);
    return n;
}

// ---------------------------------------------------------------- more CLDC / MIDP (Ninja School)
void rt_java_lang_NullPointerException_init____V(const jref& self) {}
void rt_java_lang_StringBuffer_init__Ljava_lang_String___V(const jref& self, const jref& str) { SELF(JStringBuffer)->s = sval(str); }
int32_t rt_java_lang_String_endsWith__Ljava_lang_String___Z(const jref& self, const jref& p) {
    std::u16string& s = SELF(JString)->s; std::u16string& q = sval(p);
    return s.size() >= q.size() && s.compare(s.size() - q.size(), q.size(), q) == 0;
}
int32_t rt_java_lang_String_indexOf__Ljava_lang_String_I__I(const jref& self, const jref& q, int32_t from) {
    std::u16string& s = SELF(JString)->s;
    if (from < 0) from = 0;
    if ((size_t)from > s.size()) return -1;
    size_t r = s.find(sval(q), from);
    return r == std::u16string::npos ? -1 : (int32_t)r;
}
jref rt_java_lang_String_valueOf__Ljava_lang_Object___Ljava_lang_String_(const jref& o) { return o ? o->toString() : jstr("null"); }
void rt_java_lang_Thread_yield____V() { yieldPump(); }

// Bluetooth: the DSi has none. The game only reads the address (as an id string).
jref rt_javax_bluetooth_LocalDevice_getLocalDevice____Ljavax_bluetooth_LocalDevice_() { return jref(new JLocalDevice()); }
jref rt_javax_bluetooth_LocalDevice_getBluetoothAddress____Ljava_lang_String_(const jref& self) { nn(self); return jstr("000000000000"); }

jref rt_javax_microedition_lcdui_Command_getLabel____Ljava_lang_String_(const jref& self) { return SELF(JCommand)->label; }
int32_t rt_javax_microedition_lcdui_Displayable_getWidth____I(const jref& self) { return GAME_CANVAS_W; }
int32_t rt_javax_microedition_lcdui_Displayable_getHeight____I(const jref& self) { return GAME_LOGICAL_H; }

// Fonts: one built-in 5x7 font (6 px advance, 8 px line) for every face, style and size.
jref rt_javax_microedition_lcdui_Font_getFont__III__Ljavax_microedition_lcdui_Font_(int32_t face, int32_t style, int32_t size) {
    JFont* f = new JFont(); jref r(f);
    f->face = face; f->style = style; f->size = size;
    return r;
}
int32_t rt_javax_microedition_lcdui_Font_getHeight____I(const jref& self) { nn(self); return 9; }
int32_t rt_javax_microedition_lcdui_Font_stringWidth__Ljava_lang_String___I(const jref& self, const jref& s) { nn(self); return (int32_t)sval(s).size() * 6; }
void rt_javax_microedition_lcdui_Graphics_setFont__Ljavax_microedition_lcdui_Font___V(const jref& self, const jref& f) { nn(self); }

int32_t rt_javax_microedition_lcdui_Graphics_getTranslateX____I(const jref& self) { return SELF(JGraphics)->tx; }
int32_t rt_javax_microedition_lcdui_Graphics_getTranslateY____I(const jref& self) { return SELF(JGraphics)->ty; }
void rt_javax_microedition_lcdui_Graphics_translate__II__V(const jref& self, int32_t x, int32_t y) { JGraphics* g = SELF(JGraphics); g->tx += x; g->ty += y; }

// TextBox: there is no keyboard; a text box keeps the text it was made with.
void rt_javax_microedition_lcdui_TextBox_init__Ljava_lang_String_Ljava_lang_String_II__V(const jref& self, const jref& title, const jref& text, int32_t max, int32_t cons) {
    SELF(JTextBox)->text = text ? sval(text) : std::u16string();
}
jref rt_javax_microedition_lcdui_TextBox_getString____Ljava_lang_String_(const jref& self) { return jstr(SELF(JTextBox)->text); }

jref rt_javax_microedition_media_Controllable_getControl__Ljava_lang_String___Ljavax_microedition_media_Control_(const jref& self, const jref& n) {
    return rt_javax_microedition_media_Player_getControl__Ljava_lang_String___Ljavax_microedition_media_Control_(self, n);
}
void rt_javax_wireless_messaging_Message_setAddress__Ljava_lang_String___V(const jref& self, const jref& a) { nn(self); }

// ---------------------------------------------------------------- added for Bounce Tales (Nokia, MIDP 2.0, CLDC 1.1)
namespace jrt {
struct JByteArrayInputStream : JInputStream {
    JRT_CLASS("java/io/ByteArrayInputStream", JInputStream)
};
struct JDataInputStream : JInputStream {
    JRT_CLASS("java/io/DataInputStream", JInputStream)
};
struct JDataOutputStream : JObject {
    jref out;
    JRT_CLASS("java/io/DataOutputStream", JObject)
};
struct JDirectGraphics : JObject {
    jref g;
    JRT_CLASS("com/nokia/mid/ui/DirectGraphics", JObject)
};
jref newObject3(const char* cls) {
    if (streq(cls, "java/io/ByteArrayInputStream")) return jref(new JByteArrayInputStream());
    if (streq(cls, "java/io/DataInputStream")) return jref(new JDataInputStream());
    if (streq(cls, "java/io/DataOutputStream")) return jref(new JDataOutputStream());
    if (streq(cls, "javax/microedition/lcdui/Alert")) { jref newAlert(); return newAlert(); }
#ifdef GAME_M3G
    if (!strncmp(cls, "javax/microedition/m3g/", 23)) return m3g_newObject(cls);
#endif
    return jref();
}
}
static int readByteOrEOF(const jref& self) {
    JInputStream* s = istream(self);
    if (s->pos >= s->data.size()) throwNew("java/io/EOFException");
    return s->data[s->pos++];
}
void rt_java_io_ByteArrayInputStream_init__AB__V(const jref& self, const jref& a) {
    JInputStream* s = SELF(JInputStream);
    int32_t n = alen(a);
    s->data.assign((uint8_t*)adata<int8_t>(a), (uint8_t*)adata<int8_t>(a) + n);
    s->pos = 0;
}
void rt_java_io_DataInputStream_init__Ljava_io_InputStream___V(const jref& self, const jref& in) { SELF(JInputStream)->inner = in; }
void rt_java_io_DataInputStream_close____V(const jref& self) {}
int32_t rt_java_io_DataInputStream_markSupported____Z(const jref& self) { return 1; }
void rt_java_io_DataInputStream_mark__I__V(const jref& self, int32_t) { JInputStream* s = istream(self); s->markPos = s->pos; }
void rt_java_io_DataInputStream_reset____V(const jref& self) { JInputStream* s = istream(self); s->pos = s->markPos; }
int32_t rt_java_io_DataInputStream_readByte____B(const jref& self) { return (int8_t)readByteOrEOF(self); }
int32_t rt_java_io_DataInputStream_readUnsignedShort____I(const jref& self) { int a = readByteOrEOF(self); int b = readByteOrEOF(self); return (a << 8) | b; }
int32_t rt_java_io_DataInputStream_readShort____S(const jref& self) { return (int16_t)rt_java_io_DataInputStream_readUnsignedShort____I(self); }
int32_t rt_java_io_DataInputStream_readInt____I(const jref& self) {
    uint32_t v = 0;
    for (int i = 0; i < 4; i++) v = (v << 8) | (uint32_t)readByteOrEOF(self);
    return (int32_t)v;
}
int32_t rt_java_io_DataInputStream_skipBytes__I__I(const jref& self, int32_t n) {
    JInputStream* s = istream(self);
    if (n <= 0) return 0;
    size_t left = s->data.size() - s->pos;
    if ((size_t)n > left) n = (int32_t)left;
    s->pos += n;
    return n;
}
jref rt_java_io_DataInputStream_readUTF____Ljava_lang_String_(const jref& self) {
    int n = rt_java_io_DataInputStream_readUnsignedShort____I(self);
    JInputStream* s = istream(self);
    if (s->pos + n > s->data.size()) throwNew("java/io/EOFException");
    std::u16string r = fromUtf8(s->data.data() + s->pos, n);
    s->pos += n;
    return jstr(r);
}
int32_t rt_java_io_InputStream_read__ABII__I(const jref& self, const jref& buf, int32_t off, int32_t len);
int32_t rt_java_io_InputStream_read__AB__I(const jref& self, const jref& b) {
    return rt_java_io_InputStream_read__ABII__I(self, b, 0, alen(b));
}
void rt_java_io_DataOutputStream_init__Ljava_io_OutputStream___V(const jref& self, const jref& out) { SELF(JDataOutputStream)->out = out; }
static void dosPut(const jref& self, uint8_t b) {
    jref o = SELF(JDataOutputStream)->out;
    ((JByteArrayOutputStream*)nn(o))->d.push_back(b);
}
void rt_java_io_DataOutputStream_writeByte__I__V(const jref& self, int32_t v) { dosPut(self, (uint8_t)v); }
void rt_java_io_DataOutputStream_writeShort__I__V(const jref& self, int32_t v) { dosPut(self, (uint8_t)(v >> 8)); dosPut(self, (uint8_t)v); }
void rt_java_io_ByteArrayOutputStream_init__I__V(const jref& self, int32_t) {}
void rt_java_io_ByteArrayOutputStream_write__ABII__V(const jref& self, const jref& a, int32_t off, int32_t len) {
    int32_t n = alen(a);
    if (off < 0 || len < 0 || off + len > n) throwIndex(off + len);
    std::vector<uint8_t>& d = SELF(JByteArrayOutputStream)->d;
    d.insert(d.end(), (uint8_t*)adata<int8_t>(a) + off, (uint8_t*)adata<int8_t>(a) + off + len);
}

void rt_java_lang_ArithmeticException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
void rt_java_lang_IllegalStateException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
void rt_java_lang_IllegalArgumentException_init____V(const jref& self) {}
void rt_java_lang_RuntimeException_init____V(const jref& self) {}
int32_t rt_java_lang_Float_floatToIntBits__F__I(float f) { if (f != f) return 0x7fc00000; int32_t i; memcpy(&i, &f, 4); return i; }
float rt_java_lang_Float_intBitsToFloat__I__F(int32_t i) { float f; memcpy(&f, &i, 4); return f; }
jref rt_java_lang_Integer_toString__I__Ljava_lang_String_(int32_t v) { return rt_java_lang_String_valueOf__I__Ljava_lang_String_(v); }
jref rt_java_lang_Integer_valueOf__Ljava_lang_String___Ljava_lang_Integer_(const jref& s) {
    JBox* b = new JBox("java/lang/Integer"); jref r(b);
    b->v = rt_java_lang_Integer_parseInt__Ljava_lang_String___I(s);
    return r;
}
float rt_java_lang_Math_abs__F__F(float a) { return a < 0 ? -a : a; }
// One thread runs at a time here, so there is nobody to wait for: wait() only lets time pass.
void rt_java_lang_Object_notifyAll____V(const jref& self) { nn(self); }
void rt_java_lang_Object_notify____V(const jref& self) { nn(self); }
void rt_java_lang_Object_wait__J__V(const jref& self, int64_t ms) { nn(self); pump(ms > 0 ? ms : 0); }
void rt_java_lang_Object_wait____V(const jref& self) { nn(self); pump(16); }
jref rt_java_lang_StringBuffer_append__D__Ljava_lang_StringBuffer_(const jref& self, double v) {
    char b[40]; snprintf(b, sizeof b, "%g", v);
    std::string t = b;
    if (t.find('.') == std::string::npos && t.find('e') == std::string::npos && t.find('n') == std::string::npos) t += ".0";
    sbAppendAscii(self, t.c_str());
    return self;
}
jref rt_java_lang_StringBuffer_delete__II__Ljava_lang_StringBuffer_(const jref& self, int32_t a, int32_t b) {
    std::u16string& s = SELF(JStringBuffer)->s;
    if (b > (int32_t)s.size()) b = (int32_t)s.size();
    if (a < 0 || a > b) throwNew("java/lang/StringIndexOutOfBoundsException");
    s.erase(a, b - a);
    return self;
}
int32_t rt_java_lang_StringBuffer_length____I(const jref& self) { return (int32_t)SELF(JStringBuffer)->s.size(); }
template <class T> static void acopy(JArrayBase* a, int32_t sp, JArrayBase* b, int32_t dp, int32_t n) {
    T* x = ((JArray<T>*)a)->data; T* y = ((JArray<T>*)b)->data;
    if (x == y && sp < dp) { for (int32_t i = n - 1; i >= 0; i--) y[dp + i] = x[sp + i]; }
    else for (int32_t i = 0; i < n; i++) y[dp + i] = x[sp + i];
}
void rt_java_lang_System_arraycopy__Ljava_lang_Object_ILjava_lang_Object_II__V(const jref& src, int32_t sp, const jref& dst, int32_t dp, int32_t n) {
    JArrayBase* a = (JArrayBase*)nn(src); JArrayBase* b = (JArrayBase*)nn(dst);
    if (a->sig[0] != '[' || b->sig[0] != '[') throwNew("java/lang/ArrayStoreException");
    if (n < 0 || sp < 0 || dp < 0 || sp + n > a->len || dp + n > b->len) throwIndex(sp + n);
    char ta = a->sig[1], tb = b->sig[1];
    bool ra = ta == 'L' || ta == '[', rb = tb == 'L' || tb == '[';
    if (ra != rb || (!ra && ta != tb && !((ta == 'Z' || ta == 'B') && (tb == 'Z' || tb == 'B')))) throwNew("java/lang/ArrayStoreException");
    if (n == 0) return;
    if (ra) { acopy<jref>(a, sp, b, dp, n); return; }
    if (ta == 'I' || ta == 'F') { memmove(((JArray<int32_t>*)b)->data + dp, ((JArray<int32_t>*)a)->data + sp, (size_t)n * 4); return; }
    if (ta == 'B' || ta == 'Z') { memmove(((JArray<int8_t>*)b)->data + dp, ((JArray<int8_t>*)a)->data + sp, (size_t)n); return; }
    if (ta == 'C' || ta == 'S') { memmove(((JArray<int16_t>*)b)->data + dp, ((JArray<int16_t>*)a)->data + sp, (size_t)n * 2); return; }
    switch (ta) {
    case 'I': acopy<int32_t>(a, sp, b, dp, n); break;
    case 'B': case 'Z': acopy<int8_t>(a, sp, b, dp, n); break;
    case 'C': acopy<uint16_t>(a, sp, b, dp, n); break;
    case 'S': acopy<int16_t>(a, sp, b, dp, n); break;
    case 'J': acopy<int64_t>(a, sp, b, dp, n); break;
    case 'F': acopy<float>(a, sp, b, dp, n); break;
    case 'D': acopy<double>(a, sp, b, dp, n); break;
    }
}
void rt_java_lang_System_exit__I__V(int32_t) { plat_exit(); }
void rt_java_util_Random_init__J__V(const jref& self, int64_t s) { SELF(JRandom)->setSeed(s); }
int32_t rt_java_util_Vector_contains__Ljava_lang_Object___Z(const jref& self, const jref& o) {
    for (auto& e : SELF(JVector)->v) if (e.get() == o.get() || (o && o->equals(e))) return 1;
    return 0;
}
jref rt_java_util_Vector_lastElement____Ljava_lang_Object_(const jref& self) {
    auto& v = SELF(JVector)->v;
    if (v.empty()) throwNew("java/util/NoSuchElementException");
    return v.back();
}
void rt_javax_microedition_midlet_MIDlet_notifyPaused____V(const jref& self) {}

// ---- lcdui
int32_t rt_javax_microedition_lcdui_Font_substringWidth__Ljava_lang_String_II__I(const jref& self, const jref& s, int32_t off, int32_t len) { nn(self); nn(s); return len * 6; }
void rt_javax_microedition_lcdui_Graphics_drawSubstring__Ljava_lang_String_IIIII__V(const jref& self, const jref& str, int32_t off, int32_t len, int32_t x, int32_t y, int32_t anchor) {
    std::u16string& s = sval(str);
    if (off < 0 || len < 0 || (size_t)(off + len) > s.size()) throwNew("java/lang/StringIndexOutOfBoundsException");
    rt_javax_microedition_lcdui_Graphics_drawString__Ljava_lang_String_III__V(self, jstr(s.substr(off, len)), x, y, anchor);
}
// Span fills: 32-bit stores for solid colour; alpha blend on packed RGB (5-bit alpha), no divisions.
JRT_HOT void jrt::jrt_spanFill(uint16_t* d, int n, uint16_t col) {
    if (n <= 0) return;
    if ((uintptr_t)d & 2) { *d++ = col; n--; }
    uint32_t c2 = col | (uint32_t)col << 16;
    uint32_t* d4 = (uint32_t*)d;
    int n2 = n >> 1;
    while (n2 >= 4) { d4[0] = c2; d4[1] = c2; d4[2] = c2; d4[3] = c2; d4 += 4; n2 -= 4; }
    while (n2-- > 0) *d4++ = c2;
    if (n & 1) *(uint16_t*)d4 = col;
}
JRT_HOT void jrt_spanBlend(uint16_t* d, int n, uint16_t col, int alpha) {
    int a = (alpha + 4) >> 3;                       // 0..32
    if (a >= 32) { jrt_spanFill(d, n, col); return; }
    if (a <= 0) return;
    uint32_t ca = ((col | (uint32_t)col << 16) & 0x03E07C1Fu) * a;
    int ia = 32 - a;
    for (int i = 0; i < n; i++) {
        uint32_t q = d[i];
        uint32_t x = (((q | q << 16) & 0x03E07C1Fu) * ia + ca) >> 5 & 0x03E07C1Fu;
        d[i] = (uint16_t)(0x8000 | x | x >> 16);
    }
}
// Filled triangle / polygon, scanline, pixel centres (as phones do): each edge is stepped in 16.16
// fixed point, set up with one division.
JRT_HOT void jrt_fillPoly(JGraphics* g, const int* xs, const int* ys, int n, uint16_t col, int alpha) {
    if (n < 3 || alpha <= 0) return;
#ifdef GAME_GPU
    if (g->gpu && gpu_poly(g, xs, ys, n, col, alpha)) return;
#endif
    g->touch();
    if (n > 64) n = 64;
    struct Edge { int ya, yc; int64_t x0, dx; };    // x at scanline y: x0 + (y - ya) * dx, 16.16
    Edge e[64]; int ne = 0;
    int ymin = ys[0], ymax = ys[0];
    for (int i = 0; i < n; i++) {
        int xa = xs[i], ya = ys[i], xc = xs[(i + 1) % n], yc = ys[(i + 1) % n];
        if (ya < ymin) ymin = ya; if (ya > ymax) ymax = ya;
        if (ya == yc) continue;
        if (ya > yc) { int t = xa; xa = xc; xc = t; t = ya; ya = yc; yc = t; }
        Edge& E = e[ne++];
        E.ya = ya; E.yc = yc; E.x0 = (int64_t)xa << 16;
        int ddx = xc - xa, ddy = yc - ya;
        E.dx = (ddx > -32768 && ddx < 32768) ? (int64_t)((ddx * 65536) / ddy) : ((int64_t)ddx << 16) / ddy;
    }
    int y0 = ymin + g->ty, y1 = ymax + g->ty;
    if (y0 < g->cy) y0 = g->cy;
    if (y1 > g->cy + g->ch - 1) y1 = g->cy + g->ch - 1;
    int cx0 = g->cx, cx1 = g->cx + g->cw;
    int xb[64];
    for (int yy = y0; yy <= y1; yy++) {
        int ny = 0, sy = yy - g->ty;
        for (int k = 0; k < ne; k++) {
            const Edge& E = e[k];
            if (sy < E.ya || sy >= E.yc) continue;
            int64_t xf = E.x0 + (sy - E.ya) * E.dx;
            xb[ny++] = (int)(xf >= 0 ? xf >> 16 : -((-xf) >> 16));   // truncate toward zero, as before
        }
        if (ny < 2) continue;
        for (int i = 1; i < ny; i++) for (int j = i; j > 0 && xb[j - 1] > xb[j]; j--) { int t = xb[j]; xb[j] = xb[j - 1]; xb[j - 1] = t; }
        uint16_t* d = g->dst + yy * g->w;
        for (int i = 0; i + 1 < ny; i += 2) {
            int xa = xb[i] + g->tx, xc = xb[i + 1] + g->tx;
            if (xa < cx0) xa = cx0;
            if (xc > cx1) xc = cx1;
            if (xc <= xa) continue;
#ifdef GAME_GPU
            if (g->gpu) { gpu_rect(xa, yy, xc, yy + 1, col, alpha); continue; }
#endif
            if (alpha >= 250) jrt_spanFill(d + xa, xc - xa, col); else jrt_spanBlend(d + xa, xc - xa, col, alpha);
        }
    }
}
void rt_javax_microedition_lcdui_Graphics_fillTriangle__IIIIII__V(const jref& self, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t x3, int32_t y3) { JPROF(JP_TRI);
    JGraphics* g = SELF(JGraphics);
    int xs[3] = {x1, x2, x3}, ys[3] = {y1, y2, y3};
    jrt_fillPoly(g, xs, ys, 3, g->col, 255);
}
// sin in 1/16 degree, result scaled by 16384 (table per degree, linear in between)
static int16_t kSin90[91];
static int isin16(int a16) {
    if (!kSin90[90]) for (int i = 0; i <= 90; i++) kSin90[i] = (int16_t)lround(sin(i * 3.14159265358979323846 / 180.0) * 16384.0);
    a16 %= 5760; if (a16 < 0) a16 += 5760;
    int sign = 1;
    if (a16 >= 2880) { a16 -= 2880; sign = -1; }
    if (a16 > 1440) a16 = 2880 - a16;
    int d = a16 >> 4, f = a16 & 15;
    int v = kSin90[d] + (d < 90 ? ((kSin90[d + 1] - kSin90[d]) * f) >> 4 : 0);
    return sign * v;
}
static int icos16(int a16) { return isin16(a16 + 1440); }
static int64_t isqrt64(int64_t v) {
    if (v <= 0) return 0;
    if (v < 0x40000000) {
        uint32_t x = (uint32_t)v, r = 0, b = 1u << 28;
        while (b > x) b >>= 2;
        while (b) { if (x >= r + b) { x -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; }
        return r;
    }
    uint64_t x = (uint64_t)v, r = 0, b = (uint64_t)1 << 62;
    while (b > x) b >>= 2;
    while (b) { if (x >= r + b) { x -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; }
    return (int64_t)r;
}
void rt_javax_microedition_lcdui_Graphics_fillArc__IIIIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h, int32_t start, int32_t arc) { JPROF(JP_ARC);
    JGraphics* g = SELF(JGraphics);
    if (w <= 0 || h <= 0 || arc == 0) return;
    if (arc >= 360 || arc <= -360) {
        // Whole ellipse: rows by pixel centre. In doubled coordinates (X = 2px + 1 - (2x + w),
        // Y likewise) a pixel is inside when X^2 h^2 + Y^2 w^2 <= w^2 h^2.
        int64_t C = 2 * (int64_t)x + w, D = 2 * (int64_t)y + h, ww = (int64_t)w * w, hh = (int64_t)h * h;
        bool small = w <= 255 && h <= 255;
        g->touch();
        int ry0 = y + g->ty, ry1 = y + h - 1 + g->ty;
        if (ry0 < g->cy) ry0 = g->cy;
        if (ry1 > g->cy + g->ch - 1) ry1 = g->cy + g->ch - 1;
        for (int yy = ry0; yy <= ry1; yy++) {
            int64_t Y = 2 * (int64_t)(yy - g->ty) + 1 - D;
            int64_t r = hh - Y * Y;
            if (r < 0) continue;
            int64_t X2 = small ? (int64_t)((uint32_t)ww * (uint32_t)r / (uint32_t)hh) : ww * r / hh;   // max X^2
            int64_t X = isqrt64(X2);
            // pixels with |2px + 1 - C| <= X
            int px0 = (int)((C - X) >> 1), px1 = (int)((C + X - 1) >> 1);
            int xa = px0 + g->tx, xc = px1 + 1 + g->tx;
            if (xa < g->cx) xa = g->cx;
            if (xc > g->cx + g->cw) xc = g->cx + g->cw;
            if (xc <= xa) continue;
#ifdef GAME_GPU
            if (g->gpu) { gpu_rect(xa, yy, xc, yy + 1, g->col, 255); continue; }
#endif
            jrt_spanFill(g->dst + yy * g->w + xa, xc - xa, g->col);
        }
        return;
    }
    // Part of an ellipse: polygon through the centre and the arc's outline. The points relative to
    // (x, y) depend only on the size and the angles (x << 15 drops out of the rounding), so recent
    // shapes are kept.
    struct ArcShape { int w, h, start, arc, n; int8_t ok; int16_t xs[64], ys[64]; };
    static ArcShape cache[32];
    ArcShape& a = cache[((unsigned)(w * 7 + h * 13 + start * 3 + arc * 5)) & 31];
    if (!a.ok || a.w != w || a.h != h || a.start != start || a.arc != arc) {
        int n = 0;
        int64_t C = w, D = h;   // 2x + w, 2y + h with x = y = 0
        a.xs[n] = (int16_t)((C + 1) >> 1); a.ys[n] = (int16_t)((D + 1) >> 1); n++;
        int aa = arc < 0 ? -arc : arc;
        int steps = 1 + aa / 6;
        if (steps > 60) steps = 60;
        for (int i = 0; i <= steps && n < 64; i++) {
            int a16 = start * 16 + arc * 16 * i / steps;
            // floor(cx + cos * w / 2 + 0.5), cx = x + w / 2, in units of 1/32768
            a.xs[n] = (int16_t)(((C << 14) + (int64_t)icos16(a16) * w + (1 << 14)) >> 15);
            a.ys[n] = (int16_t)(((D << 14) - (int64_t)isin16(a16) * h + (1 << 14)) >> 15);
            n++;
        }
        bool fits = w < 16000 && h < 16000;
        a.w = w; a.h = h; a.start = start; a.arc = arc; a.n = n; a.ok = fits;
        if (!fits) {   // too big for the kept points: work them out in full
            int xs[64], ys[64]; n = 0;
            int64_t C2 = 2 * (int64_t)x + w, D2 = 2 * (int64_t)y + h;
            xs[n] = (int)((C2 + 1) >> 1); ys[n] = (int)((D2 + 1) >> 1); n++;
            for (int i = 0; i <= steps && n < 64; i++) {
                int a16 = start * 16 + arc * 16 * i / steps;
                xs[n] = (int)(((C2 << 14) + (int64_t)icos16(a16) * w + (1 << 14)) >> 15);
                ys[n] = (int)(((D2 << 14) - (int64_t)isin16(a16) * h + (1 << 14)) >> 15);
                n++;
            }
            jrt_fillPoly(g, xs, ys, n, g->col, 255);
            return;
        }
    }
    int xs[64], ys[64];
    for (int i = 0; i < a.n; i++) { xs[i] = a.xs[i] + x; ys[i] = a.ys[i] + y; }
    jrt_fillPoly(g, xs, ys, a.n, g->col, 255);
}
jref rt_javax_microedition_lcdui_Image_createImage__Ljavax_microedition_lcdui_Image___Ljavax_microedition_lcdui_Image_(const jref& src) {
    JImage* s = (JImage*)nn(src);
    JImage* im = new JImage(); jref r(im);
    im->w = s->w; im->h = s->h; im->px = s->px; im->mutable_ = false;
    return r;
}
jref rt_javax_microedition_lcdui_Image_createRGBImage__AIIIZ__Ljavax_microedition_lcdui_Image_(const jref& arr, int32_t w, int32_t h, int32_t alpha) {
    if (w <= 0 || h <= 0) throwNew("java/lang/IllegalArgumentException");
    int32_t* p = adata<int32_t>(arr);
    if (alen(arr) < w * h) throwIndex(w * h);
    JImage* im = new JImage(); jref r(im);
    im->w = w; im->h = h; im->px.resize(w * h);
    for (int i = 0; i < w * h; i++) {
        uint32_t c = (uint32_t)p[i];
        bool op = !alpha || (c >> 24) >= 128;
        im->px[i] = op ? rgb555(c) : 0;
    }
    return r;
}
void rt_javax_microedition_lcdui_Image_getRGB__AIIIIIII__V(const jref& self, const jref& arr, int32_t off, int32_t scan, int32_t x, int32_t y, int32_t w, int32_t h) {
    JImage* im = SELF(JImage);
    int32_t* p = adata<int32_t>(arr);
    int32_t n = alen(arr);
    if (x < 0 || y < 0 || x + w > im->w || y + h > im->h) throwNew("java/lang/IllegalArgumentException");
    for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++) {
            int32_t i = off + r * scan + c;
            if (i < 0 || i >= n) throwIndex(i);
            uint16_t q = im->px[(y + r) * im->w + x + c];
            uint32_t rr = (q & 31) << 3, gg = ((q >> 5) & 31) << 3, bb = ((q >> 10) & 31) << 3;
            rr |= rr >> 5; gg |= gg >> 5; bb |= bb >> 5;
            p[i] = (int32_t)(((q & 0x8000) ? 0xff000000u : 0) | (rr << 16) | (gg << 8) | bb);
        }
}
// GameCanvas: getGraphics draws straight into the screen buffer, flushGraphics shows it.
void rt_javax_microedition_lcdui_game_GameCanvas_init__Z__V(const jref& self, int32_t) {}
jref rt_javax_microedition_lcdui_game_GameCanvas_getGraphics____Ljavax_microedition_lcdui_Graphics_(const jref& self) { return gameCanvasGraphics(); }
void rt_javax_microedition_lcdui_game_GameCanvas_flushGraphics____V(const jref& self) { gameCanvasFlush(); }
void rt_javax_microedition_lcdui_game_GameCanvas_paint__Ljavax_microedition_lcdui_Graphics___V(const jref& self, const jref& g) {}
int32_t rt_javax_microedition_lcdui_game_GameCanvas_getWidth____I(const jref& self) { return GAME_CANVAS_W; }
int32_t rt_javax_microedition_lcdui_game_GameCanvas_getHeight____I(const jref& self) { return GAME_LOGICAL_H; }
void rt_javax_microedition_lcdui_game_GameCanvas_setFullScreenMode__Z__V(const jref& self, int32_t) {}
int32_t rt_javax_microedition_lcdui_Canvas_getGameAction__I__I(const jref& self, int32_t k);
int32_t rt_javax_microedition_lcdui_game_GameCanvas_getGameAction__I__I(const jref& self, int32_t k) {
    return rt_javax_microedition_lcdui_Canvas_getGameAction__I__I(self, k);
}
// Nokia UI API
void rt_com_nokia_mid_ui_DeviceControl_setLights__II__V(int32_t, int32_t) {}
jref rt_com_nokia_mid_ui_DirectUtils_getDirectGraphics__Ljavax_microedition_lcdui_Graphics___Lcom_nokia_mid_ui_DirectGraphics_(const jref& g) {
    JDirectGraphics* d = new JDirectGraphics(); jref r(d);
    d->g = g;
    return r;
}
void rt_com_nokia_mid_ui_DirectGraphics_fillPolygon__AIIAIIII__V(const jref& self, const jref& xa, int32_t xo, const jref& ya, int32_t yo, int32_t n, int32_t argb) { JPROF(JP_POLY);
    JGraphics* g = (JGraphics*)nn(SELF(JDirectGraphics)->g);
    if (n <= 0) return;
    if (n > 64) n = 64;
    if (xo < 0 || yo < 0 || xo + n > alen(xa) || yo + n > alen(ya)) throwIndex(xo + n);
    int xs[64], ys[64];
    for (int i = 0; i < n; i++) { xs[i] = adata<int32_t>(xa)[xo + i]; ys[i] = adata<int32_t>(ya)[yo + i]; }
    jrt_fillPoly(g, xs, ys, n, rgb555((uint32_t)argb), (uint32_t)argb >> 24);
}

// Nokia FullCanvas (added for Tower Bloxx): a Canvas with no soft-key area.
void rt_com_nokia_mid_ui_FullCanvas_init____V(const jref& self) {}
int32_t rt_com_nokia_mid_ui_FullCanvas_getWidth____I(const jref& self) { return GAME_CANVAS_W; }
int32_t rt_com_nokia_mid_ui_FullCanvas_getHeight____I(const jref& self) { return GAME_LOGICAL_H; }
int32_t rt_com_nokia_mid_ui_FullCanvas_getGameAction__I__I(const jref& self, int32_t k) { return rt_javax_microedition_lcdui_Canvas_getGameAction__I__I(self, k); }

// ---------------------------------------------------------------- added for Tower Bloxx (MIDP 1.0, Nokia UI)
int32_t rt_java_io_DataInputStream_readUnsignedByte____I(const jref& self) { return readByteOrEOF(self); }
int32_t rt_java_io_DataInputStream_readBoolean____Z(const jref& self) { return readByteOrEOF(self) != 0; }
int32_t rt_java_io_DataInputStream_read__AB__I(const jref& self, const jref& b) {
    return rt_java_io_InputStream_read__ABII__I(self, b, 0, alen(b));
}
void rt_java_io_DataOutputStream_writeInt__I__V(const jref& self, int32_t v) {
    for (int i = 3; i >= 0; i--) dosPut(self, (uint8_t)(v >> (8 * i)));
}
void rt_java_io_DataOutputStream_writeBoolean__Z__V(const jref& self, int32_t v) { dosPut(self, v ? 1 : 0); }
void rt_java_io_DataOutputStream_writeUTF__Ljava_lang_String___V(const jref& self, const jref& s) {
    std::string u = utf8(s);
    dosPut(self, (uint8_t)(u.size() >> 8)); dosPut(self, (uint8_t)u.size());
    for (char c : u) dosPut(self, (uint8_t)c);
}
void rt_java_io_DataOutputStream_close____V(const jref& self) {}
jref rt_java_lang_StringBuffer_deleteCharAt__I__Ljava_lang_StringBuffer_(const jref& self, int32_t i) {
    std::u16string& s = SELF(JStringBuffer)->s;
    if (i < 0 || (size_t)i >= s.size()) throwNew("java/lang/StringIndexOutOfBoundsException");
    s.erase(s.begin() + i);
    return self;
}
void rt_java_lang_StringBuffer_setCharAt__IC__V(const jref& self, int32_t i, int32_t c) {
    std::u16string& s = SELF(JStringBuffer)->s;
    if (i < 0 || (size_t)i >= s.size()) throwNew("java/lang/StringIndexOutOfBoundsException");
    s[i] = (char16_t)c;
}
jref rt_java_lang_String_toCharArray____AC(const jref& self) {
    const std::u16string& s = ((JString*)nn(self))->s;
    jref a = newArray<uint16_t>((int32_t)s.size(), "[C");
    for (size_t i = 0; i < s.size(); i++) adata<uint16_t>(a)[i] = s[i];
    return a;
}
void rt_java_lang_Thread_join____V(const jref& self) {}   // other threads have already run to their end
int32_t rt_javax_microedition_lcdui_Command_getCommandType____I(const jref& self) { return SELF(JCommand)->type; }
void rt_javax_microedition_lcdui_Graphics_setColor__III__V(const jref& self, int32_t r, int32_t g, int32_t b) {
    SELF(JGraphics)->setColor(((uint32_t)(r & 255) << 16) | ((uint32_t)(g & 255) << 8) | (uint32_t)(b & 255));
}
void rt_javax_microedition_lcdui_Graphics_setStrokeStyle__I__V(const jref& self, int32_t) {}
void rt_javax_microedition_media_Player_addPlayerListener__Ljavax_microedition_media_PlayerListener___V(const jref& self, const jref&) {}
// DirectGraphics.drawImage(img, x, y, anchor, manipulation): flips (FLIP_HORIZONTAL 0x2000, FLIP_VERTICAL
// 0x4000) then a counter-clockwise rotation (90 / 180 / 270), as a drawRegion transform.
void rt_com_nokia_mid_ui_DirectGraphics_drawImage__Ljavax_microedition_lcdui_Image_IIII__V(const jref& self, const jref& img, int32_t x, int32_t y, int32_t anchor, int32_t manip) {
    JImage* im = (JImage*)nn(img);
    // 2x2 matrix acting on (x, y), screen axes (y down)
    int a = 1, b = 0, c = 0, d = 1;
    if (manip & 0x2000) a = -a;            // flip horizontal: x -> -x
    if (manip & 0x4000) d = -d;            // flip vertical: y -> -y
    int rot = (manip & 0x1fff) % 360;
    for (int k = 0; k < rot / 90; k++) {   // counter-clockwise 90 on screen: (x, y) -> (y, -x)
        int na = c, nb = d, nc = -a, nd = -b; a = na; b = nb; c = nc; d = nd;
    }
    // drawRegion transforms as matrices
    static const int T[8][4] = {
        {1, 0, 0, 1},    // 0 NONE
        {1, 0, 0, -1},   // 1 MIRROR_ROT180
        {-1, 0, 0, 1},   // 2 MIRROR
        {-1, 0, 0, -1},  // 3 ROT180
        {0, 1, 1, 0},    // 4 MIRROR_ROT270
        {0, -1, 1, 0},   // 5 ROT90 (clockwise): (x, y) -> (-y, x)
        {0, 1, -1, 0},   // 6 ROT270: (x, y) -> (y, -x)
        {0, -1, -1, 0},  // 7 MIRROR_ROT90
    };
    int tr = 0;
    for (int k = 0; k < 8; k++) if (T[k][0] == a && T[k][1] == b && T[k][2] == c && T[k][3] == d) tr = k;
    if (anchor == 0) anchor = 20;
    rt_javax_microedition_lcdui_Graphics_drawRegion__Ljavax_microedition_lcdui_Image_IIIIIIII__V(SELF(JDirectGraphics)->g, img, 0, 0, im->w, im->h, tr, x, y, anchor);
}

// ---------------------------------------------------------------- added for Crazy Penguin Catapult
void rt_javax_microedition_lcdui_Canvas_repaint____V(const jref& self);
void rt_com_nokia_mid_ui_FullCanvas_repaint____V(const jref& self) { rt_javax_microedition_lcdui_Canvas_repaint____V(self); }
void rt_com_nokia_mid_ui_FullCanvas_serviceRepaints____V(const jref& self) { rt_javax_microedition_lcdui_Canvas_serviceRepaints____V(self); }
void rt_javax_microedition_lcdui_game_GameCanvas_repaint____V(const jref& self) { rt_javax_microedition_lcdui_Canvas_repaint____V(self); }
void rt_javax_microedition_lcdui_game_GameCanvas_serviceRepaints____V(const jref& self) { rt_javax_microedition_lcdui_Canvas_serviceRepaints____V(self); }
void rt_java_io_ByteArrayInputStream_close____V(const jref& self) {}
int32_t rt_java_io_DataInputStream_read____I(const jref& self) {
    JInputStream* s = istream(self);
    if (s->pos >= s->data.size()) return -1;
    return s->data[s->pos++];
}
int32_t rt_java_io_DataInputStream_readChar____C(const jref& self) { return (uint16_t)rt_java_io_DataInputStream_readUnsignedShort____I(self); }
int64_t rt_java_io_DataInputStream_skip__J__J(const jref& self, int64_t n) {
    if (n <= 0) return 0;
    return rt_java_io_DataInputStream_skipBytes__I__I(self, n > 0x7fffffff ? 0x7fffffff : (int32_t)n);
}
void rt_java_io_DataOutputStream_write__AB__V(const jref& self, const jref& a) {
    int32_t n = alen(a); const int8_t* p = adata<int8_t>(a);
    for (int32_t i = 0; i < n; i++) rt_java_io_DataOutputStream_writeByte__I__V(self, p[i]);
}
void rt_java_lang_StringBuffer_init__I__V(const jref& self, int32_t cap) { if (cap > 0) SELF(JStringBuffer)->s.reserve(cap); }
int32_t rt_java_lang_StringBuffer_capacity____I(const jref& self) { return (int32_t)SELF(JStringBuffer)->s.capacity(); }
void rt_java_lang_StringBuffer_getChars__IIACI__V(const jref& self, int32_t b, int32_t e, const jref& dst, int32_t at) {
    std::u16string& s = SELF(JStringBuffer)->s;
    if (b < 0 || e > (int32_t)s.size() || b > e || at < 0 || at + (e - b) > alen(dst)) throwNew("java/lang/StringIndexOutOfBoundsException");
    uint16_t* d = adata<uint16_t>(dst);
    for (int32_t i = b; i < e; i++) d[at + i - b] = s[i];
}
jref rt_java_lang_StringBuffer_insert__IC__Ljava_lang_StringBuffer_(const jref& self, int32_t at, int32_t c) {
    std::u16string& s = SELF(JStringBuffer)->s;
    if (at < 0 || at > (int32_t)s.size()) throwNew("java/lang/StringIndexOutOfBoundsException");
    s.insert(s.begin() + at, (char16_t)c);
    return self;
}
int32_t rt_java_lang_String_compareTo__Ljava_lang_String___I(const jref& self, const jref& o) {
    std::u16string& a = SELF(JString)->s; std::u16string& b = sval(o);
    size_t n = a.size() < b.size() ? a.size() : b.size();
    for (size_t i = 0; i < n; i++) if (a[i] != b[i]) return (int32_t)a[i] - (int32_t)b[i];
    return (int32_t)a.size() - (int32_t)b.size();
}
int32_t rt_java_lang_String_startsWith__Ljava_lang_String_I__Z(const jref& self, const jref& p, int32_t off) {
    std::u16string& s = SELF(JString)->s; std::u16string& q = sval(p);
    if (off < 0 || (size_t)off > s.size()) return 0;
    return s.size() - off >= q.size() && s.compare(off, q.size(), q) == 0;
}
jref rt_javax_microedition_io_HttpConnection_openDataInputStream____Ljava_io_DataInputStream_(const jref& self) { nn(self); throwNew("java/io/IOException", "no network"); }
jref rt_javax_microedition_io_HttpConnection_openDataOutputStream____Ljava_io_DataOutputStream_(const jref& self) { nn(self); throwNew("java/io/IOException", "no network"); }
void rt_javax_microedition_io_HttpConnection_setRequestMethod__Ljava_lang_String___V(const jref& self, const jref&) { nn(self); throwNew("java/io/IOException", "no network"); }
// Display.callSerially: this one-thread runtime runs it at once. A call made from inside another one waits until that
// one has returned: a game whose main loop is "run() { ...; callSerially(this); }" would otherwise nest one level
// deeper with every frame until the stack is full.
void rt_javax_microedition_lcdui_Display_callSerially__Ljava_lang_Runnable___V(const jref& self, const jref& r) {
    static std::vector<jref> waiting; static bool running = false;
    if (!r) return;
    if (running) { waiting.push_back(r); return; }
    running = true;
    struct Done { ~Done() { running = false; } } done;
    jref next = r;
    for (;;) {
        jrt::nn(next)->run();
        if (waiting.empty()) return;
        next = waiting.front(); waiting.erase(waiting.begin());
    }
}
int32_t rt_javax_microedition_lcdui_Font_charWidth__C__I(const jref& self, int32_t c) { nn(self); return 6; }
int32_t rt_javax_microedition_lcdui_Graphics_getColor____I(const jref& self) { return (int32_t)(SELF(JGraphics)->rgb & 0xffffff); }
void rt_javax_microedition_lcdui_Graphics_drawChar__CIII__V(const jref& self, int32_t c, int32_t x, int32_t y, int32_t anchor) {
    std::u16string s(1, (char16_t)c);
    rt_javax_microedition_lcdui_Graphics_drawString__Ljava_lang_String_III__V(self, jstr(s), x, y, anchor);
}
// Form / TextField (the game's name entry for online scores): no keyboard here, so the form never shows.
void rt_javax_microedition_lcdui_Form_init__Ljava_lang_String___V(const jref& self, const jref&) {}
void rt_javax_microedition_lcdui_Form_addCommand__Ljavax_microedition_lcdui_Command___V(const jref& self, const jref& c) { SELF(JDisplayable)->commands.push_back(c); }
int32_t rt_javax_microedition_lcdui_Form_append__Ljava_lang_String___I(const jref& self, const jref&) { return 0; }
int32_t rt_javax_microedition_lcdui_Form_append__Ljavax_microedition_lcdui_Item___I(const jref& self, const jref&) { return 0; }
void rt_javax_microedition_lcdui_Form_setCommandListener__Ljavax_microedition_lcdui_CommandListener___V(const jref& self, const jref& l) { SELF(JDisplayable)->listener = l; }
void rt_javax_microedition_lcdui_TextField_init__Ljava_lang_String_Ljava_lang_String_II__V(const jref& self, const jref&, const jref& text, int32_t, int32_t) {
    SELF(JTextBox)->text = text ? sval(text) : std::u16string();
}
jref rt_javax_microedition_lcdui_TextField_getString____Ljava_lang_String_(const jref& self) { return jstr(SELF(JTextBox)->text); }

// ---- added for Pyramid Bloxx ----
void rt_java_io_DataOutputStream_write__I__V(const jref& self, int32_t v) { dosPut(self, (uint8_t)v); }
void rt_java_util_Vector_setElementAt__Ljava_lang_Object_I__V(const jref& self, const jref& o, int32_t i) {
    auto& v = SELF(JVector)->v;
    if (i < 0 || (size_t)i >= v.size()) throwIndex(i);
    v[i] = o;
}

// ---- added for Crazy Penguin Catapult 2 ----
jref rt_javax_microedition_lcdui_Graphics_getFont____Ljavax_microedition_lcdui_Font_(const jref& self) {
    nn(self);
    static jref def;
    if (!def) def = rt_javax_microedition_lcdui_Font_getFont__III__Ljavax_microedition_lcdui_Font_(0, 0, 0);
    return def;
}
void rt_javax_microedition_lcdui_Graphics_clipRect__IIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h) {
    JGraphics* g = SELF(JGraphics);
    int x0 = x + g->tx, y0 = y + g->ty, x1 = x0 + w, y1 = y0 + h;
    if (x0 < g->cx) x0 = g->cx;
    if (y0 < g->cy) y0 = g->cy;
    if (x1 > g->cx + g->cw) x1 = g->cx + g->cw;
    if (y1 > g->cy + g->ch) y1 = g->cy + g->ch;
    g->cx = x0; g->cy = y0; g->cw = x1 > x0 ? x1 - x0 : 0; g->ch = y1 > y0 ? y1 - y0 : 0;
}
int32_t rt_javax_microedition_lcdui_Image_isMutable____Z(const jref& self) { return SELF(JImage)->mutable_ ? 1 : 0; }
int32_t rt_java_io_InputStream_read____I(const jref& self);
int32_t rt_java_io_ByteArrayInputStream_read____I(const jref& self) { return rt_java_io_InputStream_read____I(self); }
void rt_java_util_Vector_init__II__V(const jref& self, int32_t, int32_t) {}
void rt_java_lang_IllegalArgumentException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }

// ---------------------------------------------------------------- added for Cyberpunk (Arasaka's Plot)
void rt_java_io_PrintStream_println__I__V(const jref& self, int32_t v) { char b[16]; snprintf(b, sizeof b, "%d", (int)v); plat_log(b); }
void rt_java_lang_Exception_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
struct JRuntime : JObject { JRT_CLASS("java/lang/Runtime", JObject) };
jref rt_java_lang_Runtime_getRuntime____Ljava_lang_Runtime_() { static jref r(new JRuntime()); return r; }
int64_t rt_java_lang_Runtime_freeMemory____J(const jref&) { return 4 << 20; }
int64_t rt_java_lang_Runtime_totalMemory____J(const jref&) { return 8 << 20; }
void rt_java_lang_String_init____V(const jref& self) { SELF(JString)->s.clear(); }
void rt_java_lang_String_init__ACII__V(const jref& self, const jref& a, int32_t off, int32_t len) {
    JArray<uint16_t>* c = (JArray<uint16_t>*)nn(a);
    if (off < 0 || len < 0 || off + len > c->len) throwNew("java/lang/StringIndexOutOfBoundsException");
    SELF(JString)->s.assign((const char16_t*)c->data + off, (size_t)len);
}
void rt_java_lang_String_init__AC__V(const jref& self, const jref& a) { rt_java_lang_String_init__ACII__V(self, a, 0, alen(a)); }
void rt_java_io_DataInputStream_readFully__AB__V(const jref& self, const jref& b) {
    int32_t n = alen(b), got = 0;
    while (got < n) { int32_t r = rt_java_io_InputStream_read__ABII__I(self, b, got, n - got); if (r <= 0) throwNew("java/io/EOFException"); got += r; }
}
void rt_java_io_DataOutputStream_writeChar__I__V(const jref& self, int32_t v) { dosPut(self, (uint8_t)(v >> 8)); dosPut(self, (uint8_t)v); }
int32_t rt_javax_microedition_lcdui_Display_vibrate__I__Z(const jref&, int32_t) { return 0; }
void rt_javax_microedition_lcdui_Graphics_drawArc__IIIIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h, int32_t start, int32_t arc) {
    // outline as short line segments
    if (w < 0 || h < 0 || arc == 0) return;
    if (arc > 360) arc = 360; if (arc < -360) arc = -360;
    int n = (arc < 0 ? -arc : arc) / 10 + 2; float cx = x + w * 0.5f, cy = y + h * 0.5f, rx = w * 0.5f, ry = h * 0.5f;
    int px = 0, py = 0;
    for (int i = 0; i <= n; i++) { float a = (start + arc * (float)i / n) * 3.14159265f / 180.f;
        int qx = (int)(cx + rx * cosf(a) + 0.5f), qy = (int)(cy - ry * sinf(a) + 0.5f);
        if (i) SELF(JGraphics)->drawLine(px, py, qx, qy); px = qx; py = qy; }
}
// DirectGraphics.drawPixels(short[] pixels, transparency, offset, scan, x, y, w, h, manipulation, format):
// 444 RGB, 4444 ARGB, 565 and 555 formats, flips; drawn through drawRGB.
void rt_com_nokia_mid_ui_DirectGraphics_drawPixels__ASZIIIIIIII__V(const jref& self, const jref& pix, int32_t transp, int32_t off, int32_t scan, int32_t x, int32_t y, int32_t w, int32_t h, int32_t manip, int32_t fmt) {
    if (w <= 0 || h <= 0) return;
    const int16_t* p = adata<int16_t>(pix);
#ifdef GAME_GPU
#define DP4(n) ((n) << 1 | (n) >> 3)
#define DP444(v) (uint16_t)(0x8000 | DP4((v) >> 8 & 15) | DP4((v) >> 4 & 15) << 5 | DP4((v) & 15) << 10)
    {   // GPU: the same pixels drawn again (sprite frames) reuse one converted picture, so its texture stays uploaded
        JGraphics* g = (JGraphics*)SELF(JDirectGraphics)->g.get();
        if (g && g->gpu && off >= 0 && scan >= w && off + (h - 1) * scan + w <= alen(pix)) {
            struct DPEnt { int32_t w, h, manip, fmt, transp; uint64_t sum; jref img; uint32_t used; };
            static DPEnt ent[512]; static uint32_t tick = 0; tick++;
            uint64_t sum = 1469598103934665603ull;
            for (int j = 0; j < h; j++) { const uint16_t* q = (const uint16_t*)p + off + j * scan;
                for (int i = 0; i < w; i++) sum = (sum ^ q[i]) * 1099511628211ull; }
            bool tsp = transp || fmt == 4444;
            sum ^= (uint64_t)w << 40 ^ (uint64_t)h << 50 ^ (uint64_t)manip << 20 ^ (uint64_t)fmt << 4 ^ (uint64_t)transp;
            uint32_t hk = (uint32_t)(sum ^ sum >> 29) & 511;
            DPEnt* e = nullptr;
            for (int k = 0; k < 4; k++) { DPEnt& c = ent[(hk + k) & 511];
                if (c.img && c.sum == sum && c.w == w && c.h == h && c.manip == manip && c.fmt == fmt && c.transp == transp) { e = &c; break; } }
            if (!e) {
                bool fh = manip & 0x2000, fv = manip & 0x4000, partial = false;
                JImage* im = new JImage(); jref keep(im); im->w = w; im->h = h; im->px.resize(w * h);
                for (int j = 0; j < h && !partial; j++) for (int i = 0; i < w; i++) {
                    uint32_t v = (uint16_t)p[off + j * scan + i]; uint16_t c;
                    if (fmt == 4444) { uint32_t a = v >> 12; if (tsp && a > 0 && a < 15) { partial = true; break; }
                        c = (tsp && a == 0) ? 0 : DP444(v); }
                    else if (fmt == 444) c = DP444(v);
                    else if (fmt == 565) c = 0x8000 | (v >> 11) | (v >> 6 & 31) << 5 | (v & 31) << 10;
                    else c = (transp && (v & 0x8000) == 0 && fmt == 1555) ? 0 : (uint16_t)(0x8000 | (v >> 10 & 31) | (v >> 5 & 31) << 5 | (v & 31) << 10);
                    im->px[(fv ? h - 1 - j : j) * w + (fh ? w - 1 - i : i)] = c;
                }
                if (!partial) {
                    if (!e) {   // replace the least recently used of the 4 slots
                        e = &ent[hk]; for (int k = 1; k < 4; k++) { DPEnt& c = ent[(hk + k) & 511]; if (!c.img || c.used < e->used) e = &c; }
                    }
                    e->w = w; e->h = h; e->manip = manip; e->fmt = fmt; e->transp = transp; e->sum = sum; e->img = keep;
                }
                else e = nullptr;
            }
            if (e) {
                e->used = tick;
                int X = x + g->tx, Y = y + g->ty;
                int x0 = X > g->cx ? X : g->cx, y0 = Y > g->cy ? Y : g->cy;
                int x1 = X + w < g->cx + g->cw ? X + w : g->cx + g->cw, y1 = Y + h < g->cy + g->ch ? Y + h : g->cy + g->ch;
                if (x1 <= x0 || y1 <= y0) return;
                gpu_blit((JImage*)e->img.get(), 0, 0, w, h, 0, X, Y, x0, y0, x1, y1, 255);
                return;
            }
        }
    }
#endif
    jref buf = newArray<int32_t>(w * h, "[I"); int32_t* d = adata<int32_t>(buf);
    bool fh = manip & 0x2000, fv = manip & 0x4000;
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) {
        uint32_t v = (uint16_t)p[off + j * scan + i], c;
        if (fmt == 4444) { uint32_t a = v >> 12; c = (transp ? (a * 17) << 24 : 0xff000000u) | ((v >> 8 & 15) * 17) << 16 | ((v >> 4 & 15) * 17) << 8 | (v & 15) * 17; }
        else if (fmt == 444) c = 0xff000000u | ((v >> 8 & 15) * 17) << 16 | ((v >> 4 & 15) * 17) << 8 | (v & 15) * 17;
        else if (fmt == 565) c = 0xff000000u | ((v >> 11) * 255 / 31) << 16 | ((v >> 5 & 63) * 255 / 63) << 8 | (v & 31) * 255 / 31;
        else c = (transp && (v & 0x8000) == 0 && fmt == 1555 ? 0 : 0xff000000u) | ((v >> 10 & 31) * 255 / 31) << 16 | ((v >> 5 & 31) * 255 / 31) << 8 | (v & 31) * 255 / 31;
        d[(fv ? h - 1 - j : j) * w + (fh ? w - 1 - i : i)] = (int32_t)c;
    }
    rt_javax_microedition_lcdui_Graphics_drawRGB__AIIIIIIIZ__V(SELF(JDirectGraphics)->g, buf, 0, w, x, y, w, h, transp || fmt == 4444);
}

// ---------------------------------------------------------------- added for Doom RPG
namespace jrt {
struct JAlert : JDisplayable {
    std::u16string title, text;
    JRT_CLASS("javax/microedition/lcdui/Alert", JDisplayable)
};
struct JAlertType : JObject {
    JRT_CLASS("javax/microedition/lcdui/AlertType", JObject)
};
}
// An Alert only carries the game's error message here: it is shown as the runtime's error screen.
void jrt_alertShow(const jref& a) {
    JAlert* al = (JAlert*)a.get();
    std::string m;
    for (char16_t c : al->title) m += c < 128 ? (char)c : '?';
    if (!al->text.empty()) m += ": ";
    for (char16_t c : al->text) m += c < 128 ? (char)c : '?';
    plat_fatal(m.c_str());
}
namespace jrt { jref newAlert() { return jref(new JAlert()); } }
void rt_javax_microedition_lcdui_Alert_init__Ljava_lang_String___V(const jref& self, const jref& t) { if (t) SELF(JAlert)->title = sval(t); }
void rt_javax_microedition_lcdui_Alert_setString__Ljava_lang_String___V(const jref& self, const jref& t) { SELF(JAlert)->text = t ? sval(t) : std::u16string(); }
void rt_javax_microedition_lcdui_Alert_setTimeout__I__V(const jref& self, int32_t) {}
void rt_javax_microedition_lcdui_Alert_setType__Ljavax_microedition_lcdui_AlertType___V(const jref& self, const jref&) {}
jref rt_static_javax_microedition_lcdui_AlertType_ERROR() { static jref t(new JAlertType()); return t; }
int32_t rt_java_io_DataInput_readByte____B(const jref& self) { return (int8_t)readByteOrEOF(self); }
int64_t rt_java_io_DataInputStream_readLong____J(const jref& self) {
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) v = (v << 8) | (uint64_t)readByteOrEOF(self);
    return (int64_t)v;
}
void rt_java_io_DataOutputStream_writeLong__J__V(const jref& self, int64_t v) {
    for (int i = 7; i >= 0; i--) dosPut(self, (uint8_t)(v >> (8 * i)));
}
jref rt_java_lang_Long_toString__J__Ljava_lang_String_(int64_t v) { char b[24]; snprintf(b, sizeof b, "%lld", (long long)v); return jstr(b); }
int32_t rt_java_lang_StringBuffer_charAt__I__C(const jref& self, int32_t i) {
    std::u16string& s = SELF(JStringBuffer)->s;
    if (i < 0 || (size_t)i >= s.size()) throwNew("java/lang/StringIndexOutOfBoundsException");
    return (uint16_t)s[i];
}
void rt_java_lang_StringBuffer_setLength__I__V(const jref& self, int32_t n) {
    if (n < 0) throwNew("java/lang/StringIndexOutOfBoundsException");
    SELF(JStringBuffer)->s.resize(n, u'\0');
}
jref rt_java_lang_StringBuffer_insert__ILjava_lang_String___Ljava_lang_StringBuffer_(const jref& self, int32_t at, const jref& str) {
    std::u16string& s = SELF(JStringBuffer)->s;
    if (at < 0 || at > (int32_t)s.size()) throwNew("java/lang/StringIndexOutOfBoundsException");
    s.insert((size_t)at, str ? sval(str) : std::u16string(u"null"));
    return self;
}
jref rt_java_lang_StringBuffer_insert__ILjava_lang_Object___Ljava_lang_StringBuffer_(const jref& self, int32_t at, const jref& o) {
    jref t = o ? o->toString() : jstr("null");
    return rt_java_lang_StringBuffer_insert__ILjava_lang_String___Ljava_lang_StringBuffer_(self, at, t);
}
jref rt_java_lang_String_replace__CC__Ljava_lang_String_(const jref& self, int32_t a, int32_t b) {
    std::u16string s = SELF(JString)->s;
    bool any = false;
    for (auto& c : s) if (c == (char16_t)a) { c = (char16_t)b; any = true; }
    return any ? jstr(s) : self;
}
jref rt_java_lang_String_valueOf__C__Ljava_lang_String_(int32_t c) { return jstr(std::u16string(1, (char16_t)c)); }

// ---- more calls used by Doom II RPG
void rt_java_io_IOException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
void rt_javax_microedition_rms_RecordStoreException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
void rt_javax_microedition_rms_RecordStoreFullException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
void rt_javax_microedition_rms_InvalidRecordIDException_init__Ljava_lang_String___V(const jref& self, const jref& m) { setMsg(self, m); }
void rt_java_lang_Thread_setPriority__I__V(const jref& self, int32_t) { nn(self); }
void rt_java_io_OutputStream_write__ABII__V(const jref& self, const jref& a, int32_t off, int32_t len) {
    if (nn(self)->isA("java/io/DataOutputStream")) {
        int32_t n = alen(a);
        if (off < 0 || len < 0 || off + len > n) throwIndex(off + len);
        const int8_t* p = adata<int8_t>(a);
        for (int32_t i = 0; i < len; i++) dosPut(self, (uint8_t)p[off + i]);
        return;
    }
    rt_java_io_ByteArrayOutputStream_write__ABII__V(self, a, off, len);
}
// ---- more calls used by Orcs & Elves II
jref rt_java_lang_Throwable_getMessage____Ljava_lang_String_(const jref& self) { return throwableMsg(self); }
int64_t rt_javax_microedition_media_Player_setMediaTime__J__J(const jref& self, int64_t t) { nn(self); return t < 0 ? 0 : t; }
// ---- more calls used by Shadowalker
void rt_java_util_Vector_init__I__V(const jref& self, int32_t) { nn(self); }
void rt_java_util_Vector_copyInto__ALjava_lang_Object___V(const jref& self, const jref& a) {
    JVector* v = SELF(JVector);
    int32_t n = alen(a);
    if ((int32_t)v->v.size() > n) throwIndex((int32_t)v->v.size());
    for (size_t i = 0; i < v->v.size(); i++) adata<jref>(a)[i] = v->v[i];
}
int32_t rt_java_lang_Character_toUpperCase__C__C(int32_t c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }
jref rt_javax_microedition_lcdui_Font_getDefaultFont____Ljavax_microedition_lcdui_Font_() {
    static jref def;
    if (!def) def = rt_javax_microedition_lcdui_Font_getFont__III__Ljavax_microedition_lcdui_Font_(0, 0, 0);
    return def;
}
int32_t rt_javax_microedition_lcdui_Font_getBaselinePosition____I(const jref& self) { nn(self); return 7; }
void rt_java_io_OutputStream_write__AB__V(const jref& self, const jref& a) {
    rt_java_io_OutputStream_write__ABII__V(self, a, 0, alen(a));
}
