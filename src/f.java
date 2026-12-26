import com.nokia.mid.ui.FullCanvas;
import java.io.ByteArrayInputStream;
import java.io.DataInputStream;
import java.io.EOFException;
import java.io.InputStream;
import java.util.Hashtable;
import java.util.Vector;
import javax.microedition.lcdui.Font;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;
import javax.microedition.media.Manager;
import javax.microedition.media.Player;
import javax.microedition.media.PlayerListener;
import javax.microedition.media.control.VolumeControl;
import javax.microedition.rms.RecordStore;

public final class f extends FullCanvas implements PlayerListener {
   private static e a;
   private static boolean a;
   private static boolean b;
   private static int b;
   private static String a;
   private static Image a;
   private static int c;
   private static int d;
   private static String b;
   private static Image b;
   private static int e;
   private static Hashtable a;
   private static Font a;
   private static boolean c;
   private static f a;
   private static final String[] a = new String[]{"audio/midi", "audio/wav", "audio/amr", "audio/mpeg"};
   private static Player a;
   private static Player b;
   private static int f;
   private static int g;
   private static int h;
   private static int i;
   public static int a = 4;
   private static int j;
   private static String c;
   private static byte[] a;
   private static int k;
   private static String[] b;
   private static String[][] a;
   private static String[] c;
   private static boolean d;
   private static h a;

   public static void a(int var0) {
      if ((var0 & a) != 0) {
         c = null;
         a = null;
      }
   }

   public final void keyPressed(int var1) {
      if (var1 == -6) {
         if (b != -1) {
            a.a(b, 3);
            return;
         }
      } else if (var1 == -7) {
         if (d != -1) {
            a.a(d, 3);
            return;
         }
      } else {
         a.a(var1, 0);
      }
   }

   private static void a(Player var0) {
      if (var0 != null) {
         try {
            var0.close();
            return;
         } catch (Exception var2) {
         }
      }
   }

   public static int a() {
      return a.getHeight();
   }

   public static DataInputStream a(int var0) {
      return var0 != -1 ? new DataInputStream(new ByteArrayInputStream(a(var0))) : null;
   }

   public static byte[] a(String var0) {
      e.b();
      byte[] var1 = null;

      try {
         RecordStore var2;
         var1 = (var2 = RecordStore.openRecordStore(var0, false)).getRecord(1);
         var2.closeRecordStore();
      } catch (Exception var3) {
      }

      return var1;
   }

   public static void b(int var0) {
      g = var0;
      if (g == 0) {
         f();
      }
   }

   public static byte[] a(int var0) {
      byte[] var1 = null;
      if (var0 != -1) {
         int var2 = var0 >>> 16;
         int var3 = var0 & 65535;
         a("r" + var2);
         var1 = b(var3);
      }

      return var1;
   }

   private static Player a(int var0, int var1, int var2) {
      Player var3 = null;

      try {
         if ((var3 = a(var0)).getState() != 300) {
            var3.prefetch();
         }

         var3.setLoopCount(var1);
         VolumeControl var4;
         if ((var4 = (VolumeControl)var3.getControl("VolumeControl")) != null) {
            var4.setLevel(var2 * 20);
         }

         var3.start();
      } catch (Exception var5) {
      }

      return var3;
   }

   private static int b(int var0) {
      if (var0 >= 48 && var0 <= 57) {
         return var0 - 48;
      } else if (var0 >= 97 && var0 <= 122 || var0 >= 65 && var0 <= 90) {
         if (var0 >= 65 && var0 <= 90) {
            var0 += 32;
         }

         if (var0 == 114) {
            return 1;
         } else if (var0 == 116) {
            return 2;
         } else if (var0 == 121) {
            return 3;
         } else if (var0 == 102) {
            return 4;
         } else if (var0 == 103) {
            return 5;
         } else if (var0 == 104) {
            return 6;
         } else if (var0 == 118) {
            return 7;
         } else if (var0 == 98) {
            return 8;
         } else if (var0 == 110) {
            return 9;
         } else {
            return var0 == 109 ? 0 : -1;
         }
      } else {
         return -1;
      }
   }

   public static int b() {
      return k;
   }

   private static void a(Graphics var0) {
      int var1 = e();
      int var2 = a();
      var0.setClip(0, 0, var1, var2);
      int var3 = var2 - 2;
      var0.setFont(a);
      if (b != -1) {
         if (a != null) {
            var0.drawImage(a, 2, var3 - a.getHeight(), 20);
         } else {
            boolean var4 = false;
            int var5 = var3 - 1;
            var0.setColor(0);
            var0.drawString(a, 2, var5, 36);
            var0.drawString(a, 3, var5 - 1, 36);
            var0.drawString(a, 4, var5, 36);
            var0.drawString(a, 3, var5 + 1, 36);
            var0.setColor(16777215);
            var0.drawString(a, 3, var5, 36);
         }
      }

      if (d != -1) {
         if (b != null) {
            var0.drawImage(b, var1 - 2 - b.getWidth(), var3 - b.getHeight(), 20);
            return;
         }

         int var6 = var1 - 2;
         int var7 = var3 - 1;
         var0.setColor(0);
         var0.drawString(b, var6 - 1, var7, 40);
         var0.drawString(b, var6, var7 - 1, 40);
         var0.drawString(b, var6 + 1, var7, 40);
         var0.drawString(b, var6, var7 + 1, 40);
         var0.setColor(16777215);
         var0.drawString(b, var6, var7, 40);
      }
   }

   public static String[][] a() {
      return a;
   }

   private static byte[] b(int var0) {
      int var2 = a.length;
      int var3 = c(4);
      int var4 = c(8 + var0 * 4);
      int var5;
      if (var0 == var3 - 1) {
         var5 = var2 - var4;
      } else {
         var5 = c(8 + var0 * 4 + 4) - var4;
      }

      byte[] var1 = new byte[var5];
      System.arraycopy(a, var4, var1, 0, var5);
      return var1;
   }

   public static String a(String var0, String[] var1) {
      try {
         if (var1.length == 1) {
            var0 = a(var0, "%U", var1[0]);
         } else {
            for (int var2 = 0; var2 < var1.length; var2++) {
               var0 = a(var0, "%" + var2 + "U", var1[var2]);
            }
         }
      } catch (Exception var3) {
      }

      return var0;
   }

   public static void a() {
      c = true;
      a.repaint();
      a.serviceRepaints();
      c = false;
   }

   public static void a(boolean var0) {
      d = !var0;
   }

   public final void showNotify() {
      try {
         if (!b) {
            a.startApp();
            return;
         }

         b = false;
      } catch (Throwable var2) {
      }
   }

   public static Image a(int var0) {
      Image var1 = null;
      if (var0 != -1) {
         byte[] var2;
         var1 = Image.createImage(var2 = a(var0), 0, var2.length);
      }

      return var1;
   }

   private static void a(String var0) {
      if (!var0.equals(c)) {
         e.b();
         c = var0;

         try {
            switch (j) {
               case 0:
                  a = new byte[4];
                  InputStream var1;
                  (var1 = a.getClass().getResourceAsStream(var0)).read(a, 0, 4);
                  int var2 = c(0);
                  int var3 = 4;
                  a = new byte[var2];

                  while (var3 < var2) {
                     var3 += var1.read(a, var3, var2 - var3);
                  }

                  var1.close();
                  break;
               case 1:
                  a = a(var0);
               case 2:
               default:
                  return;
            }
         } catch (Exception var4) {
            c = null;
            a = null;
         }
      }
   }

   public static void b() {
      b = -1;
      a = null;
      a = null;
      d = -1;
      b = null;
      b = null;
   }

   public static int a(int var0) {
      int var1;
      if ((var0 >= 97 && var0 <= 122 || var0 >= 65 && var0 <= 90) && (var1 = b(var0)) != -1) {
         var0 = 48 + var1;
      }

      if (var0 == 74 || var0 == 106) {
         var0 = 35;
      }

      if (var0 == 85 || var0 == 117) {
         var0 = 42;
      }

      if ((var0 < 48 || var0 > 57) && var0 != 42 && var0 != 35) {
         var1 = 0;

         try {
            var1 = a.getGameAction(var0);
         } catch (Exception var3) {
         }

         if (var1 != 0) {
            byte var5;
            if (var1 == 8) {
               var5 = 53;
            } else if (var1 == 1) {
               var5 = 50;
            } else if (var1 == 6) {
               var5 = 56;
            } else if (var1 == 2) {
               var5 = 52;
            } else if (var1 == 5) {
               var5 = 54;
            } else {
               var5 = 0;
            }

            return var5;
         } else {
            return 0;
         }
      } else {
         return var0;
      }
   }

   public static int c() {
      return a.getHeight() + 2 + 2 + 2;
   }

   public static int d() {
      return h;
   }

   public static void a(int var0, int var1, Image var2, int var3) {
      a.put(new Integer(0 | var0), new Integer(var1));
      a.put(new Integer(16777216 | var0), a(var1));
      if (var2 != null) {
         a.put(new Integer(33554432 | var0), var2);
      }

      a.put(new Integer(50331648 | var0), new Integer(var3));
   }

   public static String a(int var0) {
      String var1 = null;
      if (var0 != -1) {
         try {
            int var2 = var0 >>> 16;
            int var3 = var0 & 65535;
            a("l" + k + "_" + var2);
            byte[] var5 = b(var3);
            DataInputStream var6;
            var1 = (var6 = new DataInputStream(new ByteArrayInputStream(var5))).readUTF();
            var6.close();
         } catch (Exception var7) {
         }
      }

      return var1;
   }

   public static void c() {
      c = null;
      a = null;
   }

   public static void d() {
      if (h != 0 && b != null) {
         b = a(f, i, h);
      }
   }

   public static int e() {
      return a.getWidth();
   }

   public static char[] a(int var0, int var1) {
      if (var1 == 2 || var1 == 3) {
         if (b(var0) == -1) {
            return null;
         }

         var0 = 48 + b(var0);
      }

      if (var0 >= 48 && var0 <= 57) {
         int var2 = 48 + (var0 - 48);
         return new char[]{(char)var2};
      } else if (var0 >= 97 && var0 <= 122 || var0 >= 65 && var0 <= 90) {
         if (var0 >= 97 && var0 <= 122) {
            var0 -= 32;
         }

         return new char[]{(char)var0};
      } else {
         return null;
      }
   }

   public static void a(int var0, int var1) {
      if (h != 0 && var0 != -1) {
         f();
         g();
         i = var1;
         b = a(var0, var1, h);
         f = var0;
      }
   }

   public static void a(String var0, byte[] var1) {
      e.b();
      if (!d) {
         try {
            RecordStore.deleteRecordStore(var0);
         } catch (Exception var3) {
         }

         if (var1 != null) {
            try {
               RecordStore var2;
               (var2 = RecordStore.openRecordStore(var0, true)).addRecord(var1, 0, var1.length);
               var2.closeRecordStore();
               return;
            } catch (Exception var4) {
            }
         }
      }
   }

   public static void b(int var0, int var1) {
      String var2 = (String)a.get(new Integer(16777216 | var0));
      Image var3 = (Image)a.get(new Integer(33554432 | var0));
      int var4 = (Integer)a.get(new Integer(50331648 | var0));
      boolean var5 = true;
      int var6 = -1;
      if (var1 == 0) {
         if (var4 != 0 && var4 != 1) {
            if (d == -1) {
               var5 = false;
            } else if (var4 > e) {
               var6 = d;
               var5 = false;
            }
         } else if (b != -1) {
            if (var4 < c) {
               var6 = b;
            } else {
               var5 = false;
            }
         }

         if (var6 != -1) {
            b();
            if (var5) {
               b(var6, 3);
            } else {
               b(var6, 1);
            }
         }
      } else if (var1 != 1) {
         var5 = false;
      }

      if (var5) {
         b = var0;
         a = var3;
         a = var2;
         c = var4;
      } else {
         d = var0;
         b = var3;
         b = var2;
         e = var4;
      }
   }

   public static void e() {
      if (b != null) {
         a(b);
      }
   }

   public static void c(int var0) {
      k = var0;
   }

   public static void b(boolean var0) {
      if (var0) {
         a = false;
         b = true;
         e.a(a);
      } else {
         a = true;
      }
   }

   public static void f() {
      a(a);
      a = null;
   }

   public final void keyRepeated(int var1) {
      if (var1 != -6) {
         if (var1 != -7) {
            a.a(var1, 2);
         }
      }
   }

   public final void paint(Graphics var1) {
      if (c) {
         a.a(var1);
         a(var1);
      }
   }

   public final void playerUpdate(Player var1, String var2, Object var3) {
   }

   public final void keyReleased(int var1) {
      if (var1 != -6) {
         if (var1 != -7) {
            a.a(var1, 1);
         }
      }
   }

   public static void c(int var0, int var1) {
      if (g != 0 && var0 != -1) {
         g();
         f();
         a = a(var0, var1, g);
      }
   }

   public static void a(String var0, byte[] var1, int var2) {
      e.b();
      if (!d || var2 == 1) {
         try {
            RecordStore.deleteRecordStore(var0);
         } catch (Exception var4) {
         }

         if (var1 != null) {
            try {
               RecordStore var3;
               (var3 = RecordStore.openRecordStore(var0, true)).addRecord(var1, 0, var1.length);
               var3.closeRecordStore();
               return;
            } catch (Exception var5) {
            }
         }
      }
   }

   public static void d(int var0) {
      h = var0;
      if (h == 0) {
         g();
      } else {
         a(b);
         d();
      }
   }

   public static String a() {
      return b[k];
   }

   private static String a(String var0, String var1, String var2) {
      int var3;
      return (var3 = var0.indexOf(var1)) >= 0 ? var0.substring(0, var3) + var2 + var0.substring(var3 + var1.length()) : var0;
   }

   private static int c(int var0) {
      return (a[var0] & 0xFF) << 24 | (a[var0 + 1] & 0xFF) << 16 | (a[var0 + 2] & 0xFF) << 8 | a[var0 + 3] & 0xFF;
   }

   public static void a(e var0) {
      if (a == null) {
         a = new f();
      }

      a = var0;
   }

   public static void g() {
      a(b);
      f = -1;
      b = null;
   }

   public final void hideNotify() {
      try {
         if (!a) {
            a.pauseApp();
         }
      } catch (Throwable var2) {
      }
   }

   private static Player a(int var0) {
      try {
         Player var1;
         (var1 = Manager.createPlayer(new ByteArrayInputStream(a(var0)), a[f()])).addPlayerListener(a);
         return var1;
      } catch (Exception var2) {
         return null;
      }
   }

   public static void h() {
      e.b();
      c = new String[15];

      try {
         DataInputStream var0 = new DataInputStream(a.getClass().getResourceAsStream("p"));

         try {
            while (true) {
               byte var9 = var0.readByte();
               c[var9 - 1] = var0.readUTF();
            }
         } catch (EOFException var6) {
            var0.close();
         }
      } catch (Exception var7) {
      }

      int var8 = 0;
      Vector var1 = new Vector();
      Object var2 = null;

      do {
         c(var8);
         if ((var2 = a(1)) != null) {
            var8++;
            var1.addElement(a(0));
            var1.addElement(var2);
            var1.addElement(a(46));
         }
      } while (var2 != null);

      a = new String[var8][2];
      b = new String[var8];
      int var3 = 0;
      int var4 = 0;

      for (int var5 = 0; var5 < var8; var5++) {
         a[var5][0] = (String)var1.elementAt(var3++);
         b[var5] = (String)var1.elementAt(var3++);
         if (b[var5].equals(c[6])) {
            var4 = var5;
         }

         a[var5][1] = (String)var1.elementAt(var3++);
      }

      c(var4);
      a = new Hashtable();
      b = -1;
      d = -1;
      a = Font.getFont(32, 1, 8);
   }

   public static void a(int var0, String var1) {
      a.put(new Integer(16777216 | var0), var1);
      if (b == var0) {
         a = var1;
      }

      if (d == var0) {
         b = var1;
      }
   }

   public static String b(int var0) {
      return c[var0 - 1];
   }

   public static h a() {
      if (a == null) {
         a = new h();
      }

      return a;
   }

   public static j a() {
      return new j();
   }

   private static int f() {
      return 0;
   }

   static {
      String[] var10000 = new String[]{".mid", ".wav", ".amr", ".mp3"};
   }
}
