import javax.microedition.lcdui.Graphics;

public final class g {
   public static b[] a;
   public static int a;
   public static int b;
   public static boolean a;
   public static int c;
   public static int d;
   public static boolean b;
   public static boolean c;
   public static String a;
   public static int e;
   private static boolean e;
   public static int f;
   private static int i;
   private static int j;
   public static int g;
   public static int h;
   public static boolean d;

   public static final int a(int var0, int var1) {
      return var0 | var1;
   }

   public static final boolean a(int var0, int var1) {
      return (var0 & var1) != 0;
   }

   public static boolean a(int var0) {
      if (var0 == 0) {
         if (m.b == null) {
            m.b = new short[32];
         }

         m.c();
         c = m.F - DCTuxedo.b;
         d = 0;
      } else if (var0 == 1) {
         m.a();
      } else if (var0 == 2) {
         try {
            m.a(f.a(65538), DCTuxedo.d(), false, 2);
            f.a(f.a);
         } catch (Exception var2) {
         }
      } else if (var0 != 3) {
         if (var0 == 4) {
            m.a = null;
            m.a = new b(new short[][]{m.a[41], m.a[42], m.a[43], m.a[44], m.a[45], m.a[46], m.a[47], m.a[79], m.a[48], m.a[49]}, false);
         } else if (var0 == 5) {
            a = new b[12];
            m.j = new b(m.a[36], false);
            a[2] = new b(m.a[81], false);
            a[3] = new b(m.a[82], false);
            a[5] = new b(m.a[150], false);
            m.o = new b(m.a[34], false);
            m.o.d = 10000;
            m.o.a(1);
            m.l = new b(m.a[28], false);
            m.k = new b(m.a[21], false);
            if (m.n == null) {
               m.n = new b(m.a[80], false);
            }

            if (m.m == null) {
               m.m = new b(m.a[35], false);
            }

            a[8] = new b(m.a[38], false);
            a[9] = new b(m.a[37], false);
         } else if (var0 == 6) {
            m.i();
         } else if (var0 == 7) {
            if (DCTuxedo.i || m.a[DCTuxedo.g][5] == 2) {
               m.b();
            }
         } else if (var0 == 8) {
            m.m = m.B * 12 << 9;
            m.n = m.C * 12 << 9;
            m.a(m.a[DCTuxedo.g][5]);
            a(true);
            m.d();
         } else if (var0 == 9) {
            int var1 = m.a(c, d) * 1000 / (m.B * 4);
            m.q = c;
            m.r = d;
            b(var1);
            b = false;
         } else if (var0 == 10) {
            c = false;
            a = null;
            e = false;
            if (!DCTuxedo.a[2]) {
               DCTuxedo.a[2] = true;
               a(f.a(91));
            }

            if (!DCTuxedo.a[29] && DCTuxedo.g) {
               DCTuxedo.a[29] = true;
               a(f.a(107));
            }

            if (!DCTuxedo.a[31] && m.c) {
               DCTuxedo.a[31] = true;
               a(f.a(104));
            }

            if (!DCTuxedo.a[16] && a(DCTuxedo.l, 16)) {
               DCTuxedo.a[16] = true;
               a(f.a(100));
            }

            if (!DCTuxedo.a[17] && a(DCTuxedo.l, 8)) {
               DCTuxedo.a[17] = true;
               a(f.a(101));
            }

            if (!DCTuxedo.a[18] && a(DCTuxedo.l, 1)) {
               DCTuxedo.a[18] = true;
               a(f.a(102));
            }

            if (!DCTuxedo.a[19] && a(DCTuxedo.l, 64)) {
               DCTuxedo.a[19] = true;
               a(f.a(103));
            }

            if (!DCTuxedo.a[9] && a(DCTuxedo.l, 32)) {
               DCTuxedo.a[9] = true;
               if (!e) {
                  b = true;
               } else {
                  c = true;
               }

               a(f.a(93));
            }

            b = 0;
            DCTuxedo.h = 0;
         } else if (var0 == 11) {
            m.ad = 0;
            e = m.N;
            if (DCTuxedo.b[DCTuxedo.g] >= 2) {
               e = m.a();
            }
         } else if (var0 == 12) {
            return true;
         }
      }

      return false;
   }

   private static void a(String var0) {
      if (!e) {
         DCTuxedo.a(var0);
         DCTuxedo.e();
         e = true;
      } else {
         a = var0;
      }
   }

   private static final void b(int var0) {
      int var1 = m.o >> 16;
      int var2 = m.p >> 16;
      m.s = DCTuxedo.b >> 3;
      m.t = DCTuxedo.a >> 3;
      m.a(var1 - m.s, var2 - m.t, var0);
   }

   public static final void a(Graphics var0) {
      switch (b) {
         case 0:
            m.a(var0);
            m.b(var0);
            m.c(var0);
            if (m.a[DCTuxedo.g][5] != 2 && DCTuxedo.i) {
               m.a(var0, false);
            }

            c(var0);
            if (DCTuxedo.h < 900) {
               DCTuxedo.a(var0, (DCTuxedo.h << 8) / 900, 3);
               return;
            }
            break;
         case 1:
            m.a(var0);
            m.b(var0);
            b(var0);
            m.c(var0);
            if (m.a[DCTuxedo.g][5] != 2 && DCTuxedo.i) {
               m.a(var0, false);
            }

            c(var0);
            DCTuxedo.b(var0);
            return;
         case 2:
            m.a(m.b.getGraphics());
            m.b(m.b.getGraphics());
            b(m.b.getGraphics());
            m.c(m.b.getGraphics());
            var0.drawImage(m.b, 0, 0, 20);
            return;
         case 3:
            var0.drawImage(m.b, 0, 0, 20);
            if (m.ad > 512) {
               int var1 = m.b();
               int var2 = m.a();
               m.a(var1, m.N, var2, m.ad - 512, false);
            }

            m.b(var0, m.c, m.ac, true, false);
            DCTuxedo.b(var0);
            return;
         case 4:
            var0.drawImage(m.b, 0, 0, 20);
            m.a(var0, m.d, m.ac, false, true);
            break;
         case 5:
            m.a(var0);
            m.b(var0);
            b(var0);
            m.c(var0);
            if (m.a[DCTuxedo.g][5] != 2 && DCTuxedo.i) {
               m.a(var0, false);
            }

            c(var0);
            return;
      }
   }

   public static void a(int var0) {
      if (m.a[DCTuxedo.g][5] == 2) {
         m.d.a(var0);
      }

      switch (b) {
         case 0:
            m.b(var0);
            m.c(var0);
            m.b(var0, (m.o >> 16) - m.s, (m.p >> 16) - m.t);
            if (DCTuxedo.h < 900) {
               DCTuxedo.h += var0;
            }

            if (m.Y == 0 && DCTuxedo.h >= 900) {
               b = 1;
               return;
            }
            break;
         case 1:
            DCTuxedo.f(var0);
            m.b(var0);
            c(var0);
            m.c(var0);
            m.b(var0, (m.a.g >> 16) - m.s, (m.a.h >> 16) - m.t);
            if (!m.o.a()) {
               m.o.a(var0);
               return;
            }
            break;
         case 2:
            m.d(m.b(), m.N, m.a());
            b = 3;
            m.c.a();
            return;
         case 3:
            m.ad += var0;
         case 4:
            m.ac += var0;
            if (b == 4) {
               m.d.a(var0);
            } else {
               m.c.a(var0);
            }

            DCTuxedo.f(var0);
            if (a) {
               f.b();
               if (DCTuxedo.g) {
                  DCTuxedo.j(2);
                  return;
               }

               DCTuxedo.j(1);
            }
            break;
         case 5:
            m.b(var0);
            m.c(var0);
            m.b(var0, m.q, m.r);
            if (m.Y == 0 && m.a == 0) {
               int var1 = m.f.i;
               int var2 = m.f.j;
               m.c(var1, var2, 6);
               m.c(var1, var2, 3);
               m.b(var1, var2);
               m.a = 1;
            }

            a += var0;
            if (a > 5500) {
               b = 2;
               return;
            }
      }
   }

   private static void a() {
      if (m.i == 0 && m.a(m.a.g - (m.c << 16 >> 1), m.a.h - (m.d << 16 >> 1), m.c, m.d, 0, 0, 0) == 0) {
         m.a.a(1, 1, false);
         m.i = 1;
         m.j = 1024;
      }
   }

   private static void a(boolean var0) {
      a();
      if (f <= 0 && var0 && b == 1) {
         b();
         b = 2;
         m.a.g = m.o - (m.B >> 15);
         m.a.h = m.p;
      } else {
         a = false;
         if (!DCTuxedo.h) {
            m.i = 0;
            m.a.a(0, -1, false);
         } else {
            m.i = 1;
            m.a.a(1, 1, false);
         }

         m.a.g = m.o - (m.B >> 15);
         m.a.h = m.p;
         m.e = m.a[0];
         m.f = 0;
         m.a = 0;
         m.b = 0;
         m.S = 0;
         m.T = 0;
         m.U = 0;
         m.V = 0;
         m.W = 0;
         m.X = 0;
         m.R = -1;
         m.k = 0;
         g = 500;
         h = 0;
         i = 0;
         m.h = 1;
         if (a(DCTuxedo.l, 256)) {
            m.h = 2;
         }

         b();
         if (var0) {
            f--;
         }

         int var1 = m.H;
         if (a(DCTuxedo.l, 16)) {
            m.a = m.a[var1 - (f + 1)];
            m.l = m.a[var1 - (f + 1)] ? 1 : 0;
         } else {
            m.a = false;
            m.l = 0;
         }
      }
   }

   private static final void b() {
      m.g = Math.min(m.g, 4);
      switch (m.g) {
         case 2:
            m.I++;
            break;
         case 3:
            m.J++;
            break;
         case 4:
            m.K++;
      }

      m.g = 0;
   }

   private static void b(Graphics var0) {
      int var1 = m.s;
      int var2 = m.t;
      int var3 = var1;
      int var4 = var2;
      if (m.q == 0) {
         var3 = m.a.g >> 16;
      }

      if (m.r == 0) {
         var4 = m.a.h >> 16;
      }

      if (m.q + DCTuxedo.b - m.F == 0) {
         var3 = (m.a.g >> 16) - m.q;
      }

      if (m.r + DCTuxedo.a - m.G == 0) {
         var4 = (m.a.h >> 16) - m.r;
      }

      if (m.i != 3) {
         m.a.a(var0, var3, var4);
      }

      if (m.i == 4) {
         int var5 = ((j >> 16) * 360 >> 8) + 90;
         if ((var5 = (360 - Math.abs(var5 % 360)) / 11) < 0) {
            var5 = 0;
         }

         if (var5 > 31) {
            var5 = 31;
         }

         a[9].b(var5);
         a[9].a(var0, var3, var4);
         a[8].a(var0, var3, var4);
      }
   }

   private static void c(int var0) {
      switch (m.i) {
         case 1:
            if (m.a.a()) {
               m.a.a(2, 1000, false);
            }
         case 0:
         case 2:
            d(var0);
            return;
         case 3:
            m.j += var0;
            if (m.j > 1300 && m.Y == 0) {
               a(true);
               return;
            }

            if (m.j > 500 && m.Y != 1 && !a()) {
               b(1000);
               return;
            }
            break;
         case 4:
            j += var0 << 16 >> 3;
            if (a) {
               int var1 = 256 * m.b(j >> 16) >> 10;
               int var2 = 256 * m.c(j >> 16) >> 10;
               int var3;
               if ((var3 = m.a(m.e, m.f)) < 8500) {
                  var3 = 8500;
               }

               m.a.a(5, -1, false);
               m.e = var1 * var3 >> 8;
               m.f = var2 * var3 >> 8;
               m.i = 2;
               m.l = 0;
               a = false;
            }
      }
   }

   private static final void d(int var0) {
      if (i > 0) {
         i -= var0;
      }

      if (h > 0) {
         h -= var0;
         if (i <= 0) {
            m.c((m.a.g >> 16) + m.a(4) - 2, (m.a.h >> 16) + m.a(4) - 2, 14);
            i = 50;
         }
      }

      if (a) {
         if (m.i == 0) {
            a();
         } else if (m.h > 0 && a(DCTuxedo.l, 32)) {
            m.h--;
            m.i = 4;
            if (b) {
               DCTuxedo.f();
               b = false;
            }
         }

         if (!b) {
            DCTuxedo.f();
            if (a != null) {
               DCTuxedo.a(a);
               DCTuxedo.e();
               if (c) {
                  b = true;
               }

               a = null;
            }
         }

         a = false;
      }

      m.f = m.f + m.a[4] * var0;
      int var1 = 0;
      int var2 = 0;
      if (m.i == 0) {
         m.s = DCTuxedo.b >> 3;
         m.t = DCTuxedo.a >> 3;
         if (m.a.g >> 16 > m.B * m.D) {
            a(false);
         }

         m.f = 0;
         m.W = var1 = m.e * (m.m * var0 >> 16);
      } else if (m.i == 1) {
         m.e = m.e - (m.e >> 1) * var0 / m.a[1];
         m.f = m.f + m.a[2] * var0;
         if (m.e < 0) {
            m.e = 0;
         }

         var1 = m.e * (m.m * var0 >> 16);
         var2 = m.f * (m.n * var0 >> 16);
      } else if (m.i == 2) {
         m.f = m.f + m.a[4] * var0;
         var1 = m.e * (m.m * var0 >> 16);
         var2 = m.f * (m.n * var0 >> 16);
      }

      if (m.i != 0) {
         if (m.j >= 0) {
            int var3 = (DCTuxedo.b >> 1) - (DCTuxedo.b >> 3);
            int var4 = (DCTuxedo.a >> 1) - (DCTuxedo.a >> 3);
            m.s = (DCTuxedo.b >> 1) - (var3 * m.j >> 10);
            m.t = (DCTuxedo.a >> 1) - (var4 * m.j >> 10);
            m.j -= var0;
         } else {
            m.s = DCTuxedo.b >> 1;
            m.t = DCTuxedo.a >> 1;
         }
      }

      m.S = 0;
      m.T = 0;
      m.R = -1;
      d = false;
      int var6 = 0;
      if (m.i != 0) {
         var6 = m.a(m.a.g - (m.c << 15), m.a.h - (m.d << 15), m.c, m.d, var1, var2, 1);
      }

      if (var6 != 0) {
         e(var0);
      }

      m.a = m.a.g;
      m.b = m.a.h;
      m.a.g = m.a.g + m.W;
      m.a.h = m.a.h + m.X;
      int var7 = m.f;
      if (m.f < -m.a[23]) {
         m.f = -m.a[23];
      } else if (var7 > m.a[23]) {
         m.f = m.a[23];
      }

      m.a.a(var0);
      if ((m.i == 0 || m.i == 1) && m.a && i <= 0) {
         m.c((m.a.g >> 16) + m.a(4) - 2, (m.a.h >> 16) + m.a(4) - 2, 15);
         i = 50;
      }

      byte var5 = 3;
      if (a(DCTuxedo.l, 1)) {
         var5 += 2;
      }

      if (a(DCTuxedo.l, 128)) {
         var5 += 2;
      }

      if (m.k > var5 || g < 0) {
         m.j = 0;
         m.i = 3;
         m.c(m.a.g >> 16, m.a.h >> 16, 6);
         m.c(m.a.g >> 16, m.a.h >> 16, 3);
      }
   }

   private static final void e(int var0) {
      m.l = 0;
      if (m.i == 1) {
         m.i = 2;
         m.a.a(3, 1, false);
         m.c(m.a.g >> 16, m.a.h >> 16, 2);
      }

      int var1 = m.d(m.S * m.S + m.T * m.T) | 1;
      int var2 = (m.S << 8) / var1;
      int var3;
      int var4 = -(var3 = (m.T << 8) / var1);
      int var6;
      int var7 = (var6 = (m.e * var4 >> 8) + (m.f * var2 >> 8)) * var4 >> 8;
      int var8 = var6 * var2 >> 8;
      int var9 = m.U * var7 >> 8;
      int var10 = m.U * var8 >> 8;
      int var11;
      int var12 = -((var11 = (m.e * var2 >> 8) + (m.f * var3 >> 8)) * var2 >> 8);
      int var13 = -(var11 * var3 >> 8);
      int var14 = m.V * var12 >> 8;
      int var15 = m.V * var13 >> 8;
      m.e = var9 + var14;
      m.f = var10 + var15;
      if (m.U >= 240 && m.V <= 35) {
         h = 0;
         if (m.e < 0) {
            if (m.S == -160 && m.T == -200) {
               m.a.a(9, 0, false);
            } else if (m.T == -256) {
               m.a.a(7, 0, false);
            }
         } else if (m.S == 160 && m.T == -200) {
            m.a.a(8, 0, false);
         } else if (m.T == -256) {
            m.a.a(6, 0, false);
         }

         if (m.a(m.e, m.f) < 550) {
            g -= var0;
         } else {
            g = 500;
         }

         if (i <= 0) {
            m.c((m.a.g >> 16) + m.a(4) - 2, (m.a.h >> 16) + m.a(4) - 2, 13);
            i = 40;
         }
      } else {
         if (a(DCTuxedo.l, 1)) {
            h = 900;
         }

         m.k++;
         m.a.a(3 + m.a(3), -1, false);
         if (!d) {
            d = true;
            m.c((m.a.g >> 16) + m.W, (m.a.h >> 16) + m.X);
            return;
         }
      }
   }

   private static boolean a() {
      if (m.a() == m.b()) {
         b();
         if (DCTuxedo.g) {
            a = 0;
            b = 5;
            int var0 = m.f.i;
            int var1 = m.f.j;
            m.a(var0 - (DCTuxedo.b >> 1), var1 - (DCTuxedo.a >> 1), 3500);
         } else {
            b = 2;
         }

         return true;
      } else {
         return false;
      }
   }

   private static void c(Graphics var0) {
      int var1 = 0;
      int var2 = 0;
      int var3 = f;
      var1 = (m.o >> 16) - m.q + 15;
      var2 = (m.p >> 16) - m.r + 19;
      a[2].a(var0, var1, var2);
      var1 += 4;
      var2 += 4;
      if (var3 >= 10) {
         a[3].b(var3 / 10);
         a[3].a(var0, var1, var2);
      }

      var1 += a[3].f() + 4;
      a[3].b(var3 % 10);
      a[3].a(var0, var1, var2);
      if (DCTuxedo.g) {
         d(var0);
      } else {
         m.a(var0, m.b(), e, true, m.l);
      }
   }

   private static final void d(Graphics var0) {
      int var1 = m.z;
      int var2 = m.y;
      int var3 = (DCTuxedo.a >> 1) - 1 - 1 - f.c();
      int var4 = (DCTuxedo.a >> 1) - f.c();
      int var5 = var3 * (var2 - var1) / var2;
      int var6 = DCTuxedo.b - 4 - 6;
      int var7 = DCTuxedo.a - 4 - var4 - f.c();
      int var14 = 249 + -30 * var1 / var2;
      int var15 = 209 + -111 * var1 / var2;
      int var16 = 0 + 37 * var1 / var2;
      var0.setColor(5517086);
      var0.fillRect(var6, var7, 6, var4);
      var0.setColor(3215616);
      var0.fillRect(var6 + 1, var7 + 1, 4, var4 - 1 - 1);
      var0.setColor(var14, var15, var16);
      var0.fillRect(var6 + 1, var7 + 1 + var5, 4, var3 - var5);
   }
}
