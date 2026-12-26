import javax.microedition.lcdui.Graphics;

public final class a {
   public static final byte a = 27;
   public static final byte b = 7;
   public static final byte c = 26;
   public static final byte d = 28;
   public static final byte e = 29;
   public static final byte f = 30;
   public static final int a = 27;
   public static final int b = 31;
   public static final byte g = 17;
   public static final byte h = 14;
   public static final byte[][] a;
   public static final int[] a = new int[]{18, 8, 3, -1, -1, 12, 0, 5, 20, -1, 1, 6, 13, 21, -1, 19, 4, 9, -1, -1};
   public static final int[] b = new int[]{
      22,
      9,
      10,
      23,
      9,
      10,
      24,
      9,
      10,
      20,
      17,
      18,
      21,
      17,
      18,
      14,
      13,
      14,
      15,
      13,
      14,
      16,
      13,
      14,
      17,
      13,
      14,
      18,
      21,
      22,
      19,
      21,
      22,
      12,
      21,
      22,
      13,
      21,
      22,
      2,
      11,
      12,
      7,
      11,
      12,
      10,
      11,
      12,
      0,
      11,
      12,
      1,
      11,
      12,
      3,
      11,
      12,
      4,
      11,
      12,
      5,
      11,
      12,
      6,
      11,
      12,
      8,
      11,
      12,
      9,
      11,
      12
   };
   public static final short[] a = new short[]{0, 0, 0, 0, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 2, 0};
   private static short[][] a;
   public static int c;
   public static int d;
   private static b a;
   public static l a;
   private static int B;
   public static int e;
   public static int f;
   private static int C;
   private static int D;
   private static int E;
   private static int F;
   private static int G;
   private static int H;
   private static int I;
   public static int g;
   public static int h;
   public static int i;
   public static int j;
   public static int k;
   public static int l;
   public static int m;
   public static int n;
   public static int o;
   private static int J;
   private static int K;
   private static int L;
   private static int M;
   public static boolean a;
   private static boolean c;
   private static boolean d;
   private static boolean e;
   private static int N;
   private static int O;
   private static boolean f;
   public static String a;
   public static String b;
   public static String c;
   public static int p;
   public static int q;
   private static int P;
   public static int r;
   private static boolean g;
   private static boolean h;
   public static int s;
   public static int t;
   public static boolean b;
   public static b[] a;
   private static b b;
   public static final int u = 0;
   public static final int v = 1;
   public static final int w = 2;
   public static final int x = 3;
   public static final int y = 4;
   public static final int z = 5;
   public static final int A = 6;
   private static int Q;
   private static int R;
   private static int S;
   private static int T;
   private static int[] c;
   private static int U;
   private static int V;
   private static int W;

   private static final boolean b(int var0) {
      L += 8 * var0;
      int var1 = K * (m.m * var0 >> 16);
      int var2 = L * (m.n * var0 >> 16);
      if (a()) {
         var1 = 0;
         var2 = 0;
      }

      if (!c) {
         m.S = 0;
         m.T = 0;
         m.R = -1;
         int var3 = M >> 1;
         int var4 = 0;
         if (!e && a) {
            var4 = m.a(m.a.g - (var3 >> 1 << 16), m.a.h - (var3 >> 1 << 16), var3, var3, var1, var2, 2);
         }

         if (var4 != 0 && var4 != 3) {
            if (d || !DCTuxedo.d && (Math.abs(m.S) == 256 || Math.abs(m.T) == 256)) {
               int var11 = m.a.g + m.W >> 16;
               int var13 = m.a.h + m.X >> 16;
               var11 -= m.S < 0 ? -var3 : var3;
               if (m.R > 11) {
                  b(var11, var13, m.S, m.T);
               } else {
                  m.c(var11, var13, 6);
                  m.c(var11, var13, 3);
               }

               c();
               O = 3;
               a(true);
               c = true;
               m.c(var11, var13);
               return true;
            }

            d = true;
            int var5 = m.d(m.S * m.S + m.T * m.T);
            int var6 = (m.S << 8) / var5;
            int var7 = (m.T << 8) / var5;
            int var8 = (K * var6 >> 8) + (L * var7 >> 8);
            K -= 2 * var8 * var6 >> 8;
            L -= 2 * var8 * var7 >> 8;
            int var9 = m.a.g + m.W >> 16;
            int var10 = m.a.h + m.X >> 16;
            m.c(var9, var10);
         } else {
            m.a.g += var1;
            m.a.h += var2;
         }

         if (m.a.g < 0 || m.a.g > m.F << 16 || m.a.h < 0 || m.a.h > m.G << 16) {
            c = true;
            if (a) {
               m.H++;
               if (e) {
                  c();
                  O = 1;
               } else {
                  c();
                  O = 2;
               }
            } else {
               c();
               O = 0;
            }

            a(a);
            return true;
         }
      }

      return false;
   }

   private static void a(boolean var0) {
      if (DCTuxedo.d) {
         b();
      }

      if (r != 0 || !var0) {
         J = 700;
         h = var0;
      } else if (m.H != 0) {
         g.f = m.H;
         if (DCTuxedo.d) {
            d = 4;
         } else {
            d = 3;
         }
      } else if (DCTuxedo.d) {
         d = 4;
      } else {
         a = DCTuxedo.a(null, f.a(108));
         a.a(202, 0);
         a.a(203, 1);
         B = 0;
         a.a();
         d = 2;
      }
   }

   public static final void a() {
      B = 0;
      S = 256;
      d();
      m.e();
      m.d();
      if (DCTuxedo.d) {
         m.Y = 3;
      } else {
         m.Y = 2;
      }

      if (DCTuxedo.d) {
         if (!DCTuxedo.a[28]) {
            DCTuxedo.a[28] = true;
            DCTuxedo.a(f.a(106));
            DCTuxedo.e();
         }
      } else if (!DCTuxedo.a[1]) {
         DCTuxedo.a[1] = true;
         DCTuxedo.a(f.a(92));
         DCTuxedo.e();
      } else if (!DCTuxedo.a[13] && g.a(DCTuxedo.l, 2)) {
         DCTuxedo.a[13] = true;
         DCTuxedo.a(f.a(97));
         DCTuxedo.e();
      } else if (!DCTuxedo.a[14] && g.a(DCTuxedo.l, 4)) {
         DCTuxedo.a[14] = true;
         DCTuxedo.a(f.a(98));
         DCTuxedo.e();
      } else if (!DCTuxedo.a[15] && g.a(DCTuxedo.l, 16)) {
         DCTuxedo.a[15] = true;
         DCTuxedo.a(f.a(99));
         DCTuxedo.e();
      }

      d = 0;
      DCTuxedo.h = 0;
      r = 7;
      if (g.a(DCTuxedo.l, 2)) {
         r += 2;
      }

      if (g.a(DCTuxedo.l, 4)) {
         r += 3;
      }

      m.H = 0;
      m.a = null;
      m.a = new boolean[r];
      C = g << 16;
      D = 0;
      I = 0;
      E = m.B * h >> 2;
      F = m.B;
      M = m.B >> 1;
      G = (e >> 16) + (E * m.b(C >> 16) >> 10);
      H = (f >> 16) + (E * m.c(C >> 16) >> 10);
      e(0);
      a(true);
      c = true;
      a = true;
      if (o == 1) {
         J = 0;
      }

      b = false;
   }

   private static void b(int var0) {
      if (!DCTuxedo.d && g.a(DCTuxedo.l, 16)) {
         a[14].a(var0);
      }

      a[12].a(var0);
      a[13].a(var0);
   }

   private static void b() {
      a[13].a(1, false);
   }

   public static final boolean a(int var0) {
      if (var0 == 0) {
         if (!DCTuxedo.d && !DCTuxedo.d) {
            m.d = true;
         }

         if (m.b == null) {
            m.b = new short[32];
         }

         m.c();
         c = 200;
         O = 0;
         a = DCTuxedo.a;
         B = 0;
      } else if (var0 == 1) {
         try {
            if (m.a == null) {
               m.a(f.a(65538), 0, true, 0);
            }

            m.a(f.a(65538), DCTuxedo.d(), false, 1);
         } catch (Exception var3) {
         }
      } else if (var0 == 2) {
         m.m = m.B * 12 << 9;
         m.n = m.C * 12 << 9;
         g = true;
         m.a = new b(new short[][]{a[60], a[58], a[78], a[71], a[47], a[77], a[59]}, false);
      } else if (var0 == 3) {
         if (a == null) {
            a = new b[24];
         }

         a[1] = new b(a[61], false);
         a[3] = new b(a[63], false);
         a[4] = new b(a[64], false);
         a[6] = new b(a[52], false);
         a[12] = new b(a[72], true);
         a[13] = new b(a[73], false);
         a[20] = new b(a[115], false);
         a[21] = new b(a[117], false);
         a[22] = new b(a[116], false);
         m.j = new b(m.a[36], false);
         b = new b(a[22], false);
         a[5] = new b(a[60], false);
      } else if (var0 == 4) {
         a[7] = new b(a[57], false);
         a[16] = new b(a[56], false);
         a[17] = new b(a[55], false);
         a[18] = new b(a[54], false);
         a[19] = new b(a[53], false);
         a[11] = new b(a[76], false);
         a[8] = new b(a[81], false);
         a[9] = new b(a[82], false);
         a[14] = new b(a[25], true);
         a[15] = new b(a[74], true);
         a[23] = new b(a[39], false);
      } else if (var0 == 5) {
         a();
      } else if (var0 == 6) {
         m.a(3);
      } else if (var0 == 7) {
         m.h();
      } else if (var0 == 8) {
         m.o = new b(a[34], false);
         m.o.d = 10000;
         m.o.a(1);
         m.k = new b(a[21], false);
         m.n = new b(a[80], false);
         m.m = new b(a[35], false);
         m.l = null;
         if (DCTuxedo.d) {
            m.i();
         }
      } else if (var0 == 9) {
         a = new b(a[1], true);
         a = false;
         c = false;
         d = false;
         int var1 = m.a.g >> 16;
         int var2 = m.a.h >> 16;
         m.b(0, var1 - (DCTuxedo.b >> 1), var2 - (DCTuxedo.a >> 1));
      } else if (var0 == 10) {
         DCTuxedo.c();
         m.ad = 0;
         P = m.N;
         if (DCTuxedo.b[DCTuxedo.g] >= 2) {
            P = m.c();
         }
      } else if (var0 == 11) {
         if (f.a().compareTo("en") != 0 && f.a().compareTo("us") != 0 && f.a().compareTo("xx") != 0) {
            f = true;
            a = f.a(2);
            b = f.a(45);
            c = f.a(22);
         } else {
            f = false;
         }
      } else if (var0 == 12) {
         return true;
      }

      return false;
   }

   public static final void a(int var0) {
      DCTuxedo.f(var0);
      b(var0);
      d(var0);
      switch (d) {
         case 0:
            if (o == 1 || o == 2) {
               e(var0);
            }

            m.a.a(var0);
            c(var0);
            if (DCTuxedo.h < 800) {
               DCTuxedo.h += var0;
               return;
            }

            d = 1;
            return;
         case 1:
            if (o == 1 || o == 2) {
               e(var0);
            }

            m.a.a(var0);
            c(var0);
            int var3 = m.a.g >> 16;
            int var4 = m.a.h >> 16;
            m.b(var0, var3 - (DCTuxedo.b >> 1), var4 - (DCTuxedo.a >> 1));
            f(var0);
            m.c(var0);
            if (!m.o.a()) {
               m.o.a(var0);
               return;
            }
            break;
         case 2:
            a.a(var0);
            if ((DCTuxedo.d & 16) != 0 || (DCTuxedo.d & 512) != 0) {
               f.b();
               f.b(9, 0);
               a();
               DCTuxedo.d &= -17;
               DCTuxedo.d &= -513;
            }
         case 3:
            if (B < 2500) {
               B += var0;
            } else if (d == 3) {
               DCTuxedo.e(1002);
            }

            a.a(var0);
            m.c(var0);
            f(var0);
            int var1 = s;
            int var2 = t;
            m.b(var0, var1 - (DCTuxedo.b >> 1), var2 - (DCTuxedo.a >> 1));
            return;
         case 4:
            m.d(m.d(), m.N, m.c());
            d = 5;
            m.c.a();
            return;
         case 5:
            m.ad += var0;
         case 6:
            m.ac += var0;
            DCTuxedo.f(var0);
            if (d == 6) {
               m.d.a(var0);
            } else {
               m.c.a(var0);
            }

            if (b) {
               f.b();
               DCTuxedo.j(0);
            }
      }
   }

   private static final void c(int var0) {
      g(var0);
      if (I > 0) {
         I -= var0;
      }

      if (d == 1 && C == g << 16 && b) {
         D = i << 13;
         b();
         b = false;
         DCTuxedo.f();
      }

      if (I <= 0) {
         D = D - j * var0;
         C = C - D * var0;
      }

      if (C >> 16 > g) {
         C = g << 16;
         D = 0;
      }

      int var1 = a = m.a.g;
      int var2 = b = m.a.h;
      boolean var3 = b(var0);
      int var5 = G;
      int var6 = H;
      G = (e >> 16) + (E * m.b(C >> 16) >> 10);
      H = (f >> 16) + (E * m.c(C >> 16) >> 10);
      int var7 = (G - var5 << 16) / 5;
      int var8 = (H - var6 << 16) / 5;
      if (!var3 && !a && C != g << 16) {
         int var9 = (m.a.g - var1) / 5;
         int var10 = (m.a.h - var2) / 5;

         for (int var11 = 0; var11 < 5; var11++) {
            int var13 = F + M;
            int var14 = var5 - (var1 >> 16);
            int var15 = var6 - (var2 >> 16);
            boolean var12;
            if (var14 * var14 + var15 * var15 < var13 * var13) {
               var12 = true;
            } else {
               var12 = false;
            }

            if (var12) {
               a(var1, var2, var5, var6);
               m.a.g = var1;
               m.a.h = var2;
               G = var5;
               H = var6;
               a = true;
               D = 0;
               if (K > 0) {
                  g = false;
                  m.a.a(v, 100000, false);
               } else {
                  g = true;
                  m.a.a(A, 100000, false);
               }

               I = 256;
               m.c(m.a.g >> 16, m.a.h >> 16, 9);
               break;
            }

            var1 += var9;
            var2 += var10;
            var5 += var7 >> 16;
            var6 += var8 >> 16;
         }
      }

      if (!DCTuxedo.d && g.a(DCTuxedo.l, 16)) {
         int var16 = M << 1;
         if (m.a((m.a.g >> 16) - M, (m.a.h >> 16) - M, var16, var16, p, q, a[14])) {
            m.c(p, q, 16);
            e = true;
            N = 0;
            m.a[m.H] = true;
         }
      }

      if (e) {
         if (N <= 0) {
            m.c(m.a.g >> 16, m.a.h >> 16, 15);
            N = 10;
            return;
         }

         N -= var0;
      }
   }

   private static final void a(int var0, int var1, int var2, int var3) {
      int var4 = m.a(K, L) * c / 100;
      int var5 = (var0 >> 16) - var2;
      int var6 = (var1 >> 16) - var3;
      int var7;
      if ((var7 = m.d(var5 * var5 + var6 * var6)) == 0) {
         var7 = 1;
      }

      int var8 = (var5 << 8) / var7;
      int var9 = (var6 << 8) / var7;
      K = var8 * var4 >> 8;
      L = var9 * var4 >> 8;
   }

   private static final void b(Graphics var0) {
      if (!DCTuxedo.d) {
         if (m.d) {
            m.a(m.b.getGraphics());
            m.d = false;
         }

         var0.drawImage(m.b, 0, 0, 20);
      } else {
         m.a(var0);
      }
   }

   public static final void a(Graphics var0) {
      switch (d) {
         case 0:
         case 1:
            b(var0);
            g(var0);
            f(var0);
            i(var0);
            c(var0);
            m.c(var0);
            if (DCTuxedo.d) {
               m.a(var0, m.d(), P, true, m.l);
            }

            DCTuxedo.b(var0);
            if (d == 0) {
               DCTuxedo.a(var0, (DCTuxedo.h << 8) / 800, 1);
               return;
            }
            break;
         case 2:
         case 3:
            b(var0);
            g(var0);
            f(var0);
            i(var0);
            c(var0);
            m.c(var0);
            if (DCTuxedo.d) {
               m.a(var0, m.d(), P, true, m.l);
            }

            if (d == 2) {
               m.a(var0, a, B);
               return;
            }

            if (d == 3) {
               if (B < 2048) {
                  var0.setColor(362173);
                  int var3;
                  if ((var3 = ((a.g() + DCTuxedo.a) * B >> 11) - a.g()) > 0) {
                     var0.fillRect(0, 0, DCTuxedo.b, var3);
                  }

                  a.a(var0, DCTuxedo.b >> 1, var3);
                  return;
               }

               int var10 = B - 2048;
               int var7 = Math.min(255, 5 + 74 * var10 / 452);
               int var8 = Math.min(255, 134 + 59 * var10 / 452);
               int var9 = Math.min(255, 189 + 51 * var10 / 452);
               var0.setColor(var7, var8, var9);
               var0.fillRect(0, 0, DCTuxedo.b, DCTuxedo.a);
               return;
            }
            break;
         case 4:
            b(m.b.getGraphics());
            g(m.b.getGraphics());
            f(m.b.getGraphics());
            i(m.b.getGraphics());
            c(m.b.getGraphics());
            var0.drawImage(m.b, 0, 0, 20);
            return;
         case 5:
         case 6:
            var0.drawImage(m.b, 0, 0, 20);
            if (d == 5) {
               if (m.ad > 512) {
                  int var1 = m.d();
                  int var2 = m.c();
                  m.a(var1, m.N, var2, m.ad - 512, false);
               }

               m.b(var0, m.c, m.ac, true, false);
               DCTuxedo.b(var0);
               return;
            }

            m.b(var0, m.d, m.ac, true, false);
      }
   }

   private static void c(Graphics var0) {
      int var1 = m.q;
      int var2 = m.r;
      int var3 = (e >> 16) - var1;
      int var4 = (f >> 16) - var2;
      if (!a[13].a()) {
         a[13].a(var0, var3, var4);
      } else {
         a[12].a(var0, var3, var4);
      }

      var0.setColor(1117966);
      var0.drawLine(var3, var4, G - var1, H - var2);
      var0.setColor(4010021);
      var0.drawLine(var3 - 1, var4, G - var1 - 1, H - var2);
      var0.drawLine(var3, var4 - 1, G - var1, H - var2 - 1);
      var0.setColor(5981741);
      var0.drawLine(var3, var4 - 2, G - var1, H - var2 - 2);
      var0.drawLine(var3, var4 - 2, G - var1, H - var2 - 2);
      a[1].a(var0, var3, var4);
      int var5;
      if ((var5 = Math.abs((((C >> 16) * 360 >> 8) - 270) % 360) / 12 + 2) < 0) {
         var5 = 0;
      }

      if (var5 > 31) {
         var5 = 31;
      }

      a[23].b(var5);
      a[23].a(var0, G - var1, H - var2);
      if (o == 2) {
         e(var0);
      } else if (o == 1) {
         d(var0);
      }

      h(var0);
      if (!DCTuxedo.d && g.a(DCTuxedo.l, 16)) {
         a[14].a(var0, p - m.q, q - m.r);
      }

      if (!c) {
         if (o == 1 && !a) {
            var5 = T;
            if (T > 128) {
               var5 = 255 - var5;
            }

            var5 /= 19;
            m.a.a(x, 0, false);
            m.a.b(var5 + 3);
         } else if (o == 2 && !a) {
            int var6;
            if ((var6 = T + 64 & 0xFF) > 128) {
               var5 = 0;
            } else {
               var5 = 1 + var6 / 22;
            }

            m.a.a(w, 0, false);
            m.a.b(var5);
         } else if (a) {
            if (K > 0) {
               if (g) {
                  g = false;
                  m.a.a(v, 100000, false);
               }
            } else if (!g) {
               g = true;
               m.a.a(A, 100000, false);
            }
         }

         m.a.a(var0, (m.a.g >> 16) - var1, (m.a.h >> 16) - var2);
      }

      if (!DCTuxedo.d && (J > 0 || d == 3)) {
         switch (O) {
            case 0:
               return;
            case 1:
               a(var0, a[20], b);
               break;
            case 2:
               a(var0, a[21], c);
               return;
            case 3:
               a(var0, a[22], a);
               return;
         }
      }
   }

   private static final void a(Graphics var0, b var1, String var2) {
      int var3 = (e >> 16) - m.q;
      int var4 = (f >> 16) - m.r - (f ? m.C : 0);
      if (f) {
         DCTuxedo.a[0].a(var0, var2, var3, var4, 65);
      } else {
         if (!var1.a()) {
            var1.a(var0, var3, var4);
         }
      }
   }

   private static final void d(int var0) {
      a[20].a(var0);
      a[21].a(var0);
      a[22].a(var0);
   }

   private static final void c() {
      a[20].b(0);
      a[21].b(0);
      a[22].b(0);
   }

   private static void d(Graphics var0) {
      int var1 = m.q;
      int var2 = m.r;
      int var4 = l - var2;
      int var6 = R - var2;
      int var8 = (var4 - var6 << 8) / 15;
      int var9 = 0;
      int var10 = var4 << 8;
      int var11 = k - var1;
      int var12 = Q - var1;
      m.b[0] = var12;
      m.b[1] = var11;
      m.b[2] = var12;
      m.b[3] = var12;
      if (!a) {
         m.b[0] = m.b[0] + var11;
         m.b[0] = m.b[0] >> 1;
         int var14 = m.c(S >> 1 & 0xFF);
         m.b[3] = var12 - (25 + (50 * var14 >> 10)) * (700 - J) / 700;
      }

      var11 = !a ? 3 : 0;

      for (int var17 = 0; var17 < 15 + var11; var17++) {
         int var13 = var17;
         if (!a) {
            var13 = Math.min(var17, 15);
         }

         var9 = m.e(var13 << 12 >> 4);
         var10 -= var8;
         a[11].a(var0, var9, var10 >> 8);
      }
   }

   private static void e(Graphics var0) {
      int var1 = m.q;
      int var2 = m.r;
      int var4 = l - var2;
      int var6 = R - var2;
      int var8 = (var4 - var6 << 8) / 15;
      int var9 = 0;
      int var10 = var4 << 8;
      int var11 = k - var1;
      int var12 = k - var1;
      m.b[0] = var12;
      m.b[1] = var11;
      m.b[2] = var12;
      m.b[3] = var12;
      byte var13 = 1;
      if (!a) {
         var13 = 3;
      }

      m.b[0] = m.b[0] + var11;
      m.b[0] = m.b[0] >> 1;
      int var14 = m.c(S >> 1 & 0xFF);
      m.b[3] = var12 - (7 + (13 * var13 * var14 >> 10)) * (700 - J) / 700;

      for (int var16 = 0; var16 < 15; var16++) {
         var12 = var16;
         if (!a) {
            var12 = Math.min(var16, 15);
         }

         var9 = m.e(var12 << 12 >> 4);
         var10 -= var8;
         a[11].a(var0, var9, var10 >> 8);
      }
   }

   private static boolean a() {
      if (o == 1) {
         if (!a) {
            m.a.g = Q << 16;
            m.a.h = R << 16;
            K = 0;
            L = 7000;
            return true;
         }
      } else if (o == 2 && !a) {
         m.a.h = R << 16;
         K = 0;
         L = 7000;
         return true;
      }

      return false;
   }

   private static void e(int var0) {
      S += var0;
      int var1 = m;
      int var2 = n;
      int var3 = (m.B >> 1) * 3 * var1 / 100;
      int var4 = m.B * var1 / 100;
      T = S * var2 / 100 & 0xFF;
      int var5 = T;
      int var6 = m.C * 2;
      int var7 = m.c(var5);
      Q = k + (var3 * var7 >> 10);
      var7 = m.b(var5);
      int var8 = var4 * var7 >> 10;
      if (o == 1 && var8 < 0) {
         var8 = -var8;
      }

      R = l + var6 + var8;
   }

   private static final void d() {
      c = new int[80];

      for (int var0 = 0; var0 < 80; var0++) {
         c[var0] = 0;
      }
   }

   private static final void f(int var0) {
      for (int var1 = 0; var1 < 20; var1++) {
         int var2 = var1 * 4;
         int var3;
         if (c[var2 + 2] != 0 && ((var3 = (c[var2 + 2] - 1) % 8) == 2 || var3 == 6)) {
            c[var2 + 3] = c[var2 + 3] + (var0 << 2);
            if (c[var2 + 3] > 10000 && c[var2 + 3] < 80000) {
               c[var2 + 3] = 10000;
            }

            if (c[var2 + 3] < 160000) {
               int var4 = (c[var2 + 0] >> 16) / m.B;
               int var5 = (c[var2 + 1] >> 16) / m.C;
               if (var4 >= 1 && var4 < m.D - 1 && var5 >= 0 && var5 < m.E && m.b(var4, var5) == 27) {
                  c[var2 + 3] = 160000;
               }
            } else if (c[var2 + 3] > 160000) {
               c[var2 + 3] = c[var2 + 3] + var0 * 30;
            }

            c[var2 + 1] = c[var2 + 1] + (c[var2 + 3] >> 4) * var0;
            if (c[var2 + 1] >> 16 > m.G) {
               for (int var6 = 0; var6 < 4; var6++) {
                  c[var2 + var6] = 0;
               }
            }
         }
      }
   }

   private static final void f(Graphics var0) {
      for (int var1 = 0; var1 < 20; var1++) {
         int var2 = 4 * var1;
         int var3 = (c[var2 + 0] >> 16) - m.q;
         int var4 = (c[var2 + 1] >> 16) - m.r;
         int var5;
         if ((var5 = c[var2 + 2]) != 0) {
            int var7 = var5 - 1 & 7;
            int var6 = (var5 - 1) / 8;
            a[3 + var6].b(var7);
            a[3 + var6].a(var0, var3, var4);
         }
      }
   }

   private static final void b(int var0, int var1, int var2, int var3) {
      for (int var4 = 0; var4 < 20; var4++) {
         int var5 = var4 * 4;
         if (c[var5 + 2] == 0) {
            c[var5 + 0] = var0 << 16;
            c[var5 + 1] = var1 << 16;
            c[var5 + 3] = 0;
            byte var6 = 0;
            if (var2 == 0 && var3 == 256) {
               var6 = 0;
            } else if (var2 == -160 && var3 == 200) {
               var6 = 1;
            } else if (var2 == -256 && var3 == 0) {
               var6 = 2;
            } else if (var2 == -160 && var3 == -200) {
               var6 = 3;
            } else if (var2 == 0 && var3 == -256) {
               var6 = 4;
            } else if (var2 == 160 && var3 == -200) {
               var6 = 5;
            } else if (var2 == 256 && var3 == 0) {
               var6 = 6;
            } else if (var2 == 160 && var3 == 200) {
               var6 = 7;
            }

            if (var6 == 0) {
               c[var5 + 2] = (short)(var6 + 1);
               return;
            }

            c[var5 + 2] = (short)(var6 + 1 + m.a(2) * 8);
            return;
         }
      }
   }

   private static final int a() {
      if (V == 0) {
         return 17;
      } else if (V == 1) {
         return 18;
      } else if (V == 2) {
         return 19;
      } else if (V == 3) {
         return 7;
      } else {
         return V == 4 ? 16 : -1;
      }
   }

   private static void g(int var0) {
      if (!DCTuxedo.d) {
         W += var0;
         if (W > 2000) {
            a[a()].a(var0);
         }

         if (a[a()].a()) {
            W = 0;
            a[a()].b(0);
            V++;
            if (V > 4) {
               V = 0;
            }

            a[a()].b(0);
         }
      }

      if (U >= 0) {
         W = 0;
         a[a()].b(0);
         U -= var0;
      }

      if (J >= 0) {
         W = 0;
         a[a()].b(0);
         J -= var0;
         if (J < 0) {
            m.a.g = k << 16;
            m.a.h = l - (m.a.g() >> 1) << 16;
            K = 0;
            int var1 = m.a(Math.abs(m));
            if (m < 0) {
               var1 = -var1;
            }

            L = n + var1 << 5;
            a = false;
            c = false;
            d = false;
            if (o == 1) {
               m.a.a(x, -1, false);
            } else {
               m.a.a(u, 0, false);
            }

            U = 750;
            e = false;
            if (h) {
               r--;
               h = false;
            }
         }
      }
   }

   private static final void g(Graphics var0) {
      int var1 = b.f();
      int var2;
      int var3 = (var2 = k - m.q - var1) / var1 + 2;
      int var4 = l - m.r;
      b.b(1);

      for (int var5 = 0; var5 < var3; var5++) {
         b.a(var0, var2, var4);
         var2 -= var1;
      }

      b.b(0);
      b.a(var0, k - m.q, var4);
   }

   private static void h(Graphics var0) {
      int var1 = 30 * m.B / 20;
      int var2 = Math.min((k - m.q) / var1 + 2, r);
      byte var3 = 0;
      if ((o == 1 || o == 2) && J >= 0) {
         var3 = 1;
         int var4;
         if (o == 2) {
            var4 = k - m.q;
         } else {
            var4 = Q - m.q;
         }

         int var5 = R - m.r;
         int var6 = k - m.q;
         int var7 = l - m.r - 22;
         int var8 = 0;
         var8 = 2 - J / 234;
         int var9 = var4 + (var6 - var4) * J / 700;
         int var10 = var5 + (var7 - var5) * J / 700;
         m.a.a(z, 1, false);
         m.a.b(var8);
         m.a.a(var0, var9, var10);
      }

      byte var15 = 0;
      int var16 = 0;
      int var18 = 0;
      int var19 = 0;
      if (U >= 0) {
         var18 = U / 126;
         var16 = U * var1 / 750;
         var15 = 1;
         var19 = U / 126;
      }

      for (int var20 = var3; var20 < var2; var20++) {
         int var11 = k - var20 * var1 - var16 - m.q;
         if (o == 1 || o == 2) {
            var11 -= 8;
         }

         int var12 = l - m.r;
         switch (var15) {
            case 0:
               if ((var20 + r) % 3 == 0 && W > 2000) {
                  a[a()].a(var0, var11, var12);
               } else {
                  a[6].a(var0, var11, var12);
               }
               break;
            case 1:
               if ((var20 + r & 2) == 0) {
                  a[5].b(var18);
                  a[5].a(var0, var11, var12);
               } else {
                  a[15].b(var19);
                  a[15].a(var0, var11, var12);
               }
         }
      }

      if (J >= 0 && !h) {
         int var21 = l - m.r;
         int var22 = m.q - var1;
         int var23;
         if ((var23 = k - var2 * var1 - var16) > var22) {
            int var13 = var23 - var22;
            int var14 = var23 - var13 * J / 700 - m.q;
            m.a.a(y, 1, false);
            m.a.a(var0, var14, var21 + -8);
         }
      }
   }

   private static void i(Graphics var0) {
      int var1 = r;
      int var2 = o == 0 ? -m.B : -(m.B << 1);
      int var3 = k - m.q + var2;
      int var4 = l - m.r + 4;
      a[8].a(var0, var3, var4);
      var3 += 4;
      var4 += 4;
      if (var1 >= 10) {
         a[9].b(var1 / 10);
         a[9].a(var0, var3, var4);
      }

      var3 += a[9].f() + 4;
      a[9].b(var1 % 10);
      a[9].a(var0, var3, var4);
   }

   private static boolean b() {
      if (DCTuxedo.d && m.c() == m.d()) {
         d = 4;
         return true;
      } else {
         return false;
      }
   }

   static {
      a = new byte[][]{
         {0, 5, 1},
         {1, 6, 1},
         {2, 7, 1},
         {3, 8, 1},
         {4, 9, 1},
         {5, a, 1},
         {6, a, 1},
         {7, 10, 1},
         {8, a, 1},
         {9, a, 1},
         {10, a, 0},
         {a, a, 0},
         {c, a, 0},
         {e, a, 0},
         {f, a, 0}
      };
   }
}
