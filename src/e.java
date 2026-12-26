import javax.microedition.lcdui.Display;
import javax.microedition.lcdui.Displayable;
import javax.microedition.lcdui.Graphics;
import javax.microedition.midlet.MIDlet;
import javax.microedition.midlet.MIDletStateChangeException;

public abstract class e extends MIDlet implements Runnable {
   private long a;
   private int a;
   private int[] a;
   private int b;
   private boolean b;
   public boolean a;
   private boolean c;
   private boolean d;
   private boolean e;
   private boolean f;
   private static e a;
   private static Thread a;
   private static boolean g;

   public e() {
      a = this;
      f.a(this);
      f.b(true);
   }

   public static e a() {
      return a;
   }

   public void run() {
      try {
         if (!this.b) {
            this.a = new int[8];
            this.a();
            f.h();
            this.b(2);
            this.b = true;
         } else if (this.e) {
            this.b(1);
            this.d = false;
            this.e = false;
            f.a();
         }

         if (!this.d && !this.a) {
            int var1 = this.a();
            if (!g) {
               f.a().a(this.b());
            }

            g = false;
            this.a(var1);
            f.a();
         }

         Thread.yield();
      } catch (Exception var12) {
      } finally {
         if (!this.a && !this.d) {
            Display.getDisplay(this).callSerially(this);
         } else {
            synchronized (this) {
               this.f = false;
            }
         }
      }

      if (this.a && !this.c) {
         f.f();
         f.g();
         this.b(3);
         this.notifyDestroyed();
      }
   }

   public void destroyApp(boolean var1) throws MIDletStateChangeException {
      f.f();
      f.g();
      this.c = var1;
      this.a = true;
      if (var1) {
         this.b(3);

         try {
            if (a != null) {
               a.join();
               a = null;
            }

            return;
         } catch (Exception var3) {
         }
      }
   }

   public void pauseApp() {
      if (!this.d) {
         f.e();
         f.f();
         this.b(0);
         this.d = true;
      }
   }

   public void startApp() throws MIDletStateChangeException {
      if (this.b) {
         this.a = System.currentTimeMillis();
         this.e = true;
         synchronized (this) {
            if (this.d && !this.f) {
               this.f = true;
               Display.getDisplay(this).callSerially(this);
            }
         }
      } else {
         synchronized (this) {
            if (!this.f) {
               this.f = true;
               Display.getDisplay(this).callSerially(this);
            }
         }
      }
   }

   public abstract void a(Graphics var1);

   public abstract void a(int var1);

   public abstract void a(int var1, int var2);

   public abstract void b(int var1);

   public abstract String[][] a();

   public abstract String a(int var1);

   public l a() {
      return new l();
   }

   public void a() {
      this.a = System.currentTimeMillis();
      this.a = 0;

      for (int var1 = 0; var1 < 8; var1++) {
         this.a[var1] = 40;
      }

      this.b = 320;
   }

   public final int a() {
      long var1;
      int var3 = (int)((var1 = System.currentTimeMillis()) - this.a);
      this.a = var1;
      this.b = this.b - Math.min(this.a[this.a], 500);
      this.b = this.b + Math.min(var3, 500);
      this.a[this.a] = var3;
      this.a = this.a + 1 & 7;
      return this.b >> 3;
   }

   public final int b() {
      int var1;
      if ((var1 = this.a - 1) < 0) {
         var1 = 7;
      }

      return this.a[var1];
   }

   public static void a(Displayable var0) {
      Display.getDisplay(a).setCurrent(var0);
   }

   public static boolean a(String var0) {
      boolean var1 = true;

      try {
         boolean var2 = false;
         if (a.platformRequest(var0)) {
            a.destroyApp(false);
         }
      } catch (Exception var3) {
         var1 = false;
      }

      return var1;
   }

   public static void b() {
      g = true;
   }
}
