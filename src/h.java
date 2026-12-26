import javax.microedition.lcdui.Graphics;

public final class h implements Runnable {
   private l a;
   private l[] a;
   private String a;
   private int a = 0;
   private int b;
   private int c;
   private boolean a;
   private int d;
   private int e;
   private boolean b;
   private boolean c;

   public h() {
      this.a = f.b(10);
      this.c = this.a != null;
      this.b = !"nolink".equals(this.a);
      String var1;
      if ((var1 = f.b(11)) != null) {
         this.c = Integer.parseInt(var1) * 1000;
      }

      String var2;
      if ((var2 = f.b(12)) != null) {
         this.e = Integer.parseInt(var2);
         if (this.e != 0) {
            byte[] var3;
            if ((var3 = f.a("pc")) != null) {
               this.d = var3[0];
            } else {
               var3 = new byte[1];
            }

            this.d++;
            var3[0] = (byte)this.d;
            f.a("pc", var3, 1);
            if (this.d > this.e) {
               this.a = 1;
            }
         }
      }
   }

   public final boolean a(int var1) {
      if (!this.c) {
         return false;
      } else if (var1 == 2) {
         f.a(false);
         if (this.d > this.e) {
            this.a = 1;
         } else {
            this.a = 0;
         }

         return true;
      } else if (var1 == 4) {
         this.a = false;
         this.a = 2;
         return true;
      } else {
         return false;
      }
   }

   public final int a(int var1) {
      if (!this.c) {
         return 2;
      } else {
         byte var2 = 0;
         boolean var3 = false;
         if (this.a == null) {
            this.a();
         }

         if (this.a != null && this.a == this.a[this.a]) {
            int[] var4;
            if ((var4 = this.a.a(var1)) != null) {
               if (var4[1] == 1) {
                  this.a = true;
                  var2 = 4;
               } else if (var4[1] == 24) {
                  e.a(this.a);
                  var2 = 3;
                  var3 = true;
               } else if (var4[1] == 5) {
                  this.a = true;
                  var2 = 4;
               } else if (var4[1] == 6) {
                  var2 = 3;
                  var3 = true;
               }
            }
         } else {
            this.a = this.a[this.a];
            this.a.a();
         }

         if (var2 != 0) {
            this.a = 0;
            f.b();
            this.a = null;
            this.a = null;
         }

         if (var3) {
            try {
               e.a().destroyApp(false);
            } catch (Exception var5) {
            }
         }

         return var2;
      }
   }

   public final void a(Graphics var1) {
      if (this.c) {
         if (this.a != null) {
            this.a.a(var1, 0, 0);
         }
      }
   }

   public final void a(int var1, int var2) {
      if (this.c) {
         if (this.a != null) {
            this.a.c(var1, var2);
         }
      }
   }

   public final void run() {
   }

   private void a() {
      String var1 = f.a(146);
      String var2;
      if (this.e > 0) {
         var1 = var1 + "\\n" + f.a(f.a(149), new String[]{"" + (this.e - this.d + 1)});
         if (this.d > this.e) {
            var2 = f.a(148);
         } else {
            var2 = f.a(147);
         }
      } else {
         var2 = f.a(147);
      }

      String var3;
      if (this.b) {
         f.a(24, 144, null, 0);
         var2 = var2 + "\\n" + f.a(150);
         var3 = f.a(153);
      } else {
         var2 = var2 + "\\n" + f.a(151);
         var3 = f.a(151);
      }

      this.a = new l[3];
      this.a[0] = e.a().a();
      this.a[0].a(1, 2, 0);
      this.a[0].a(f.a(145), null, 1);
      this.a[0].a(1, 1, var1, null, 0);
      this.a[0].a(1, 0);
      this.a[0].b(f.e(), f.a());
      this.a[1] = e.a().a();
      this.a[1].a(1, 2, 0);
      this.a[1].a(f.a(145), null, 1);
      this.a[1].a(1, 1, var2, null, 0);
      if (this.b) {
         this.a[1].a(24, 0);
      }

      this.a[1].a(6, 1);
      this.a[1].b(f.e(), f.a());
      this.a[2] = e.a().a();
      this.a[2].a(1, 2, 0);
      this.a[2].a(f.a(145), null, 1);
      this.a[2].a(1, 1, var3, null, 0);
      if (this.b) {
         this.a[2].a(24, 0);
      }

      if (this.d > this.e) {
         this.a[2].a(6, 1);
      } else {
         this.a[2].a(5, 1);
      }

      this.a[2].b(f.e(), f.a());
   }

   public final void a(int var1) {
      if (this.a && this.c != 0) {
         this.b += var1;
         if (this.b > this.c) {
            this.a = 1;
            this.a = false;
            e.a().b(5);
         }
      }
   }

   public final String a() {
      return !this.c ? null : f.a(152);
   }
}
