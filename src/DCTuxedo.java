import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import javax.microedition.lcdui.Font;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;

public class DCTuxedo extends e {
   public static int a;
   public static int b;
   public static boolean b = true;
   private static Image a;
   private static String a;
   private static Image[] a;
   public static boolean c = false;
   private static int q;
   private static byte[] c = new byte[]{50, 54, 56, 50, 55, 50, 56, 52, 50};
   private static b[] c;
   private static b a;
   private static int r;
   private static String[] a;
   private static int s;
   public static int c;
   private static int t;
   private static int u;
   private static int v;
   private static int w;
   private static int x;
   private static boolean l;
   private static int y;
   private static int z;
   private static l[] a;
   private static int[] d;
   private static int A;
   private static int B = -1;
   private static short[][] b;
   private static b[] d;
   private static int C;
   private static b[] e;
   public static int d;
   private static j a;
   private static h a;
   private static int D;
   public static int[] a = new int[9];
   private static boolean m;
   private boolean n;
   private static int E;
   public static int e;
   public static int f;
   private static final int[][] a = new int[][]{{32, 0, 16}, {32, 0, 0}, {32, 0, 8}};
   public static Font[] a;
   public static c[] a;
   public static short[][] a;
   public static byte[] a;
   public static int[] b;
   private static int F;
   private static int G;
   private static int H;
   private static int I;
   private static int J;
   private static int K;
   private static int L;
   public static int g;
   public static b[] a;
   public static b[] b;
   public static int h;
   private static int M;
   private static int N;
   private static int O;
   private static int P;
   private static int Q;
   private static b b;
   private static int R;
   public static boolean d;
   public static boolean e;
   public static boolean f;
   public static boolean g;
   public static boolean h;
   public static boolean i;
   public static byte[] b;
   public static int[] c;
   public static int i;
   public static int j;
   public static byte a;
   private static int S;
   public static int k;
   public static int l;
   public static boolean j;
   private static l b;
   private static byte b;
   private static int T;
   private static int U;
   private static l c;
   public static int m = -1;
   public static int n;
   public static int o = 0;
   public static boolean k;
   public static int p;
   public static l a;
   public static boolean[] a;
   private static b[] f;
   private static b c;

   public static final int c() {
      switch (k) {
         case 0:
            return 5;
         case 1:
            return 10;
         case 2:
            return 20;
         case 3:
            return 30;
         case 4:
            return 40;
         case 5:
            return 50;
         case 6:
            return 65;
         case 7:
            return 80;
         default:
            return 96;
      }
   }

   public static final boolean a() {
      return k <= 8;
   }

   public final l a() {
      return new l();
   }

   public final void a(int var1, int var2) {
      if (a[0] == 0) {
         a[0] = 1;
      }

      b = true;
      int var3 = f.a(var1);
      switch (c) {
         case 0:
            if (var2 == 0) {
               if (var1 == c[q]) {
                  q++;
                  if (q == c.length) {
                     q = 0;
                     c = true;
                     d(9);
                  }
               } else {
                  q = 0;
               }
            }

            if (a[0] == 0) {
               a[0] = 1;
            }

            if (B != -1) {
               a[B].c(var1, var2);
               return;
            }
            break;
         case 1:
            return;
         case 2:
            if (var2 == 0 && (var3 == 53 || var3 == 42)) {
               d |= 16;
               return;
            }
            break;
         case 3:
            if (var2 == 3 && var1 == 14) {
               d |= 16;
            }

            if (var2 == 0 && var3 == 53) {
               d |= 16;
               return;
            }
            break;
         case 6:
         case 7:
         case 8:
         case 9:
            if (var2 == 3 && var1 == 7) {
               d |= 1;
               return;
            }

            if (var2 == 3 && var1 == 2) {
               d |= 16;
               return;
            }

            if (var2 == 3 && var1 == 1) {
               d |= 16;
               return;
            }

            if (c == 6) {
               a[16].c(var1, var2);
            } else if (c == 7) {
               a[17].c(var1, var2);
            } else if (c == 9) {
               a[19].c(var1, var2);
            } else {
               a[18].c(var1, var2);
            }

            if (var2 == 0 && var3 == 53) {
               d |= 16;
               return;
            }
            break;
         case 13:
            if (var2 == 0) {
               switch (var3) {
                  case 42:
                     if (c && b[g] < 2) {
                        if (m.a[g][4] == 3) {
                           b[g] = 5;
                        } else {
                           b[g] = 4;
                           i += 3;
                           j += 3;
                        }

                        e(13);
                     }
                  case 43:
                  case 44:
                  case 45:
                  case 46:
                  case 47:
                  case 48:
                  case 49:
                  case 51:
                  default:
                     break;
                  case 50:
                     r(2);
                     break;
                  case 52:
                     r(0);
                     break;
                  case 53:
                     r(4);
                     break;
                  case 54:
                     r(1);
                     break;
                  case 55:
                     if (c) {
                        if (m.b == null) {
                           m.b = new short[32];
                           m.c();
                        }

                        e(8);
                     }
                     break;
                  case 56:
                     r(3);
               }
            }

            if (var2 == 3) {
               if (var1 == 9) {
                  d(4);
               }

               if (var1 == 205 && Q == -1 && g < 39 && m.a[g][4] > 0) {
                  n = 0;
                  p = 0;
                  k = false;
                  if (b[g] >= 2) {
                     m.d = true;
                     c(21);
                     return;
                  }

                  e(1001);
                  return;
               }
            }
            break;
         case 14:
            i.a(var1, var2);
            return;
         case 15:
            a.a(var1, var2);
            return;
         case 16:
            k.a(var1, var2);
            return;
         case 18:
            a.a(var1, var2);
            break;
         case 20:
            if (b == 1) {
               b.c(var1, var2);
            }

            if (var2 == 0) {
               switch (var3) {
                  case 53:
                     p = 0;
                     n = 0;
                     f.b();
                     h(b.h);
                     q(3);
                     c(13);
               }
            }

            if (var2 == 3 && var1 != 0) {
               if (var1 == 201) {
                  p = 0;
                  n = 0;
                  f.b();
                  h(b.h);
                  e(13);
               } else if (var1 == 5 && b == 1) {
                  p = 0;
                  n = 0;
                  p(5);
               }
            }

            int var7 = b.h;
            if (U != var7) {
               a(f.a(a(var7)));
               p = 1;
               U = var7;
               return;
            }
            break;
         case 21:
            if (var2 == 3 && var1 == 2) {
               d |= 16;
               return;
            }

            if (var2 == 3 && var1 == 7) {
               d |= 8;
               return;
            }

            if (var2 == 0) {
               switch (var3) {
                  case 53:
                     d |= 16;
                     d |= 16;
               }
            }

            a[21].c(var1, var2);
            return;
         case 22:
            if (var2 == 3 && var1 == 14) {
               d |= 16;
            }

            if (var2 == 0 && var3 == 53) {
               d |= 16;
            }

            if (var2 == 3 && var1 == 9) {
               d(4);
               return;
            }
            break;
         case 24:
            return;
         case 1001:
            if (a.d == 2) {
               a.a.c(var1, var2);
            } else if (m.c != null) {
               if (a.d == 5) {
                  m.c.c(var1, var2);
               } else if (a.d == 6) {
                  m.d.c(var1, var2);
               }
            }

            if (var2 == 0) {
               switch (var3) {
                  case 42:
                     if (c && !d) {
                        f();
                        g.f = m.H = a.r;
                        a.d = 3;
                     }
                  case 43:
                  case 44:
                  case 45:
                  case 46:
                  case 47:
                  case 48:
                  case 49:
                  case 51:
                  case 55:
                  default:
                     break;
                  case 50:
                     d |= 4;
                     break;
                  case 52:
                     d |= 1;
                     break;
                  case 53:
                     d |= 16;
                     a.b = true;
                     break;
                  case 54:
                     d |= 2;
                     break;
                  case 56:
                     d |= 8;
               }
            }

            if (var2 == 1) {
               switch (var3) {
                  case 50:
                     d &= -5;
                  case 51:
                  case 55:
                  default:
                     break;
                  case 52:
                     d &= -2;
                     break;
                  case 53:
                     d &= -17;
                     a.b = false;
                     break;
                  case 54:
                     d &= -3;
                     break;
                  case 56:
                     d &= -9;
               }
            }

            if (a.d == 2) {
               if (var2 == 3 && var1 == 202) {
                  f.b();
                  f.b(9, 0);
                  a.a();
                  d &= -17;
                  return;
               }

               if (var2 == 3 && var1 == 203) {
                  f.b();
                  f.b(9, 0);
                  e(13);
                  return;
               }
            } else if (a.d != 5 && a.d != 6) {
               if (var2 == 3 && var1 == 9) {
                  d(4);
                  return;
               }
            } else {
               if (var1 == 1) {
                  a.b = true;
               }

               if (var1 == 200) {
                  m.ac = 0;
                  m.d.a();
                  a.d = 6;
               }

               if (var1 == 5) {
                  m.ad = m.a(m.d(), m.N, m.c(), 0, true);
                  m.ac = 0;
                  m.c.a();
                  a.d = 5;
                  return;
               }
            }
            break;
         case 1002:
            if (m.c != null) {
               if (g.b == 3) {
                  m.c.c(var1, var2);
               } else if (g.b == 4) {
                  m.d.c(var1, var2);
               }
            }

            if (var2 == 3) {
               if (var1 == 9) {
                  d(4);
               }

               if (g.b == 3 || g.b == 4) {
                  if (var1 == 1) {
                     g.a = true;
                  }

                  if (var1 == 200) {
                     m.ac = 0;
                     m.d.a();
                     g.b = 4;
                  }

                  if (var1 == 5) {
                     m.ad = m.a(m.b(), m.N, m.a(), 0, true);
                     m.ac = 0;
                     m.c.a();
                     g.b = 3;
                  }
               }
            }

            if (var2 == 0) {
               switch (var3) {
                  case 42:
                     if (c && !d) {
                        f();
                        int var4 = m.a();

                        for (int var5 = 0; var5 < var4; var5++) {
                           m.a(7, 1);
                        }

                        if (g) {
                           g.a = 0;
                           g.b = 5;
                           int var8 = m.f.i;
                           int var6 = m.f.j;
                           m.a(var8 - (b >> 1), var6 - (a >> 1), 3500);
                        } else {
                           g.b = 2;
                        }
                     }
                  case 43:
                  case 44:
                  case 45:
                  case 46:
                  case 47:
                  case 48:
                  case 49:
                  case 51:
                  case 55:
                  default:
                     break;
                  case 50:
                     d |= 4;
                     break;
                  case 52:
                     d |= 1;
                     break;
                  case 53:
                     d |= 16;
                     g.a = true;
                     break;
                  case 54:
                     d |= 2;
                     break;
                  case 56:
                     d |= 8;
               }
            }

            if (var2 == 1) {
               switch (var3) {
                  case 50:
                     d &= -5;
                     return;
                  case 52:
                     d &= -2;
                     return;
                  case 53:
                     d &= -17;
                     g.a = false;
                  case 51:
                  case 55:
                  default:
                     return;
                  case 54:
                     d &= -3;
                     return;
                  case 56:
                     d &= -9;
               }
            }
            break;
         case 1004:
            m.d(var1, var2);
            return;
      }
   }

   private static void h() {
      if (i >= 96) {
         e(9);
      } else {
         e(7);
      }
   }

   public static void b(int var0, int var1) {
      M = var0;
      N = var1;
      K = m.a[g][0] - (b >> 1) << 16;
      L = m.a[g][1] - (a >> 1) << 16;
      O = m.a[g][0] << 16;
      P = m.a[g][1] << 16;
      F = M - (b << 15);
      G = N - (a << 15);
      k(1024);
      if (F < 0) {
         F = 0;
      } else if (m.F > b && F >> 16 > m.F - b) {
         F = m.F - b << 16;
      }

      if (G >> 16 < m.C) {
         G = m.C << 16;
      } else {
         if (m.G > a && G >> 16 > m.G - a) {
            G = m.G - a << 16;
         }
      }
   }

   private static final void k(int var0) {
      K = m.a[g][0] - (b >> 1) << 16;
      L = m.a[g][1] - (a >> 1) << 16;
      O = m.a[g][0] << 16;
      P = m.a[g][1] << 16;
      H = (K - F) / var0;
      I = (L - G) / var0;
      J = var0;
   }

   public final void b(int var1) {
      if (var1 == 2) {
         c(24);
      }

      if (var1 == 0) {
         a[0] = 0;
         d.a(false);
         l.a = 0;
         if (c == 1 || c == 1000 || c == 24) {
            b = false;
         } else if (c != 0 && c != 16 && c != 14 && c != 15 && c != 1 && c != 24 && c != 18 && c != 2) {
            d(4);
         } else if (c == 2) {
            b = false;
            d(2);
         } else {
            b = false;
         }

         d.a(false);
      }

      if (var1 == 1) {
         if (c == 0 && B != 4 && B != 5 && B != 1 && B != 0 && B != 3 && d.a(65539, -1, false)) {
            a[0] = 2;
         }

         l.a = 0;
         d = 0;
      }

      if (var1 == 5) {
         z();
         c(18);
         a[6] = 0;
         a[7] = 2;
      }
   }

   private static void i() {
      d.a(true);
      f.b();
      String[] var0 = new String[]{f.a(27), f.a(29), f.a(31), f.a(33)};
      String[] var1 = new String[]{f.a(28), f.a(30), f.a(32), f.a(57)};
      Image[] var2 = new Image[]{f.a(131075), f.a(131076), f.a(131077), null};
      k.a(var0, null, var1, var2);
   }

   public final String[][] a() {
      return new String[][]{{f.a(139)}};
   }

   public final String a(int var1) {
      return "" + var1;
   }

   public final void a() {
      System.currentTimeMillis();
   }

   public final void a(int var1) {
      k();
      j();
      if (c == 0 && B != 4 && B != 5 && B != 1 && B != 0 && B != 3 && a[0] == 1 && d.a(65539, -1, false)) {
         a[0] = 2;
      }

      switch (c) {
         case 0:
            if (B < 2) {
               o();
               this.n = true;
               return;
            }

            E += var1;
            if (E <= 20) {
               return;
            }

            if (E > 200) {
               E = 200;
            }

            o();
            m(E);
            break;
         case 1:
            o(var1);
            return;
         case 2:
            D += var1;
            if (d != 0) {
               if (D < 3000) {
                  D = 3000;
               } else {
                  D = 6000;
               }

               d = 0;
            }

            if (D >= 6000) {
               a[0] = null;
               a[2] = null;
               d(2);
               return;
            }

            return;
         case 3:
            D += var1;
            c[r].a(var1);
            boolean var4 = false;
            if (c[r].a()) {
               switch (r) {
                  case 6:
                     D = 0;
                  default:
                     r++;
                     break;
                  case 7:
                     var4 = true;
               }
            }

            if (d != 0) {
               var4 = true;
            }

            if (var4) {
               e(22);
               return;
            }

            return;
         case 5:
            return;
         case 6:
         case 7:
         case 8:
         case 9:
            E += var1;
            if (E <= 20) {
               return;
            }

            if (E > 200) {
               E = 200;
            }

            a.a(E);
            if (c == 6) {
               a[16].a(E);
            } else if (c == 9) {
               a[19].a(E);
            } else if (c == 8) {
               a[18].a(E);
            } else {
               a[17].a(E);
            }

            n(E);
            S = S + E;
            if (d != 0) {
               if (c == 8) {
                  h();
               } else if (c != 7 && c != 9) {
                  if (c == 6) {
                     if ((d & 16) != 0) {
                        m();
                     }

                     d(2);
                  } else {
                     e(22);
                  }
               } else if ((d & 16) != 0) {
                  j(2);
               } else {
                  c(6);
               }
            }
            break;
         case 14:
            if (i.a(var1) != 0) {
               d.a(65539, -1, false);
               d(2);
               return;
            }

            return;
         case 15:
            if (a.a(var1) == 1) {
               d.a(d.a, -1, true);
               d(2);
               return;
            }

            return;
         case 16:
            if (k.a(var1) != 0) {
               d(2);
               return;
            }

            return;
         case 17:
            q();
            return;
         case 18:
            int var3;
            if ((var3 = a.a(var1)) != 0) {
               m = var3 == 4;
               if (var3 == 3 && a[6] == 13) {
                  d(2);
                  return;
               }

               if (a[6] == 17) {
                  c(0, 2);
                  return;
               }

               if (a[6] == 0) {
                  d(a[7]);
                  return;
               }

               c(a[6]);
               return;
            }

            return;
         case 20:
            if (F < 0) {
               F = 0;
            } else if (m.F > b && F >> 16 > m.F - b) {
               F = m.F - b << 16;
            }

            if (G >> 16 < m.C) {
               G = m.C << 16;
            } else if (m.G > a && G >> 16 > m.G - a) {
               G = m.G - a << 16;
            }

            g(var1);
            return;
         case 21:
            S += var1;
            a[21].a(var1);
            if (d != 0) {
               if ((d & 16) != 0) {
                  e(1001);
                  return;
               }

               if (b[1] < 2) {
                  if (g != 39) {
                     a(f.a(95));
                  } else {
                     a(f.a(94));
                  }

                  e();
                  k = true;
               }

               m.d = true;
               c(13);
               return;
            }

            return;
         case 22:
            h = 512;
         case 13:
            E += var1;
            if (E > 20) {
               if (E > 200) {
                  E = 200;
               }

               if (h < 512) {
                  h = h + E;
               } else {
                  if (c == 22) {
                     S = S + E;
                     if (S > 5000 || d != 0) {
                        F = m.a[g][0] - (b >> 1) << 16;
                        G = m.a[g][1] - (a >> 1) << 16;
                        H = 0;
                        I = 0;
                        J = 0;
                        c(13);
                     }
                  }

                  if (c == 13) {
                     f(E);
                     if (m > 0) {
                        if (m > 15000) {
                           m = -1;
                        } else {
                           m += var1;
                        }
                     }
                  }

                  b[2].a(E);
                  b[13].a(E);
                  b[14].a(E);
                  b[15].a(E);
                  b[12].a(E);
                  if (a != null && a[3] != null) {
                     a[3].a(E);
                  }

                  n(E);
                  switch (Q) {
                     case -1:
                        if (b.a() && R == 0) {
                           b.a(2, -1, false);
                           R = 1000 + m.a(3000);
                        } else if (R < 0) {
                           b.a(2 + m.a(4), 1, false);
                           R = 0;
                        } else if (R > 0) {
                           R -= var1;
                        }
                        break;
                     case 0:
                        N = N - 4500 * E;
                        if (N < P) {
                           N = P;
                           Q = -1;
                           A();
                           b.a(2 + m.a(4), 1, false);
                        }
                        break;
                     case 1:
                        M = M + 4500 * E;
                        if (M > O) {
                           M = O;
                           Q = -1;
                           A();
                           b.a(2 + m.a(4), 1, false);
                        }
                        break;
                     case 2:
                        N = N + 4500 * E;
                        if (N > P) {
                           N = P;
                           Q = -1;
                           A();
                           b.a(2 + m.a(4), 1, false);
                        }
                        break;
                     case 3:
                        M = M - 4500 * E;
                        if (M < O) {
                           M = O;
                           Q = -1;
                           A();
                           b.a(2 + m.a(4), 1, false);
                        }
                  }

                  b.a(E);
               }

               this.n = true;
               E = 0;
               return;
            }

            return;
         case 23:
            if (a[1] == 100) {
               c(0, 5);
               return;
            }

            if (a[1] == 75) {
               a(true);
               a[1] = 100;
               return;
            }

            if (a[1] == 25) {
               u();
               a[1] = 75;
               return;
            }

            a[1] = 25;
            return;
         case 24:
            B();
            return;
         case 1000:
            if (l) {
               if (w >= x || v >= 151) {
                  l(z);
                  return;
               }

               if (v == 0) {
                  if (f == null) {
                     f = new b[4];
                  }

                  if (y != 3) {
                     if (c == null) {
                        int var2;
                        switch (var2 = m.a(4)) {
                           case 0:
                              f[var2] = new b(b.a(b[134]), false);
                              break;
                           case 1:
                              f[var2] = new b(b.a(b[135]), false);
                              break;
                           case 2:
                              f[var2] = new b(b.a(b[136]), false);
                              break;
                           case 3:
                              f[var2] = new b(b.a(b[137]), false);
                        }

                        c = f[var2];
                        return;
                     }
                  } else {
                     c = null;
                  }

                  v++;
                  return;
               }

               if (a[v] == 1) {
                  if (a[v] == null) {
                     a[v] = b.a(b[v]);
                  }

                  w++;
                  a[v] = 2;
               }

               if (w < x) {
                  while (v < 151 && a[v] != 1) {
                     v++;
                  }
               }
            }

            return;
         case 1001:
            E += var1;
            if (E <= 20) {
               return;
            }

            if (E > 200) {
               E = 200;
            }

            a.a(E);
            break;
         case 1002:
            E += var1;
            if (E <= 20) {
               return;
            }

            if (E > 200) {
               E = 200;
            }

            g.a(E);
            if (i || m.a[g][5] == 2) {
               e = e + E;
            }

            f = f + E;
            break;
         case 1004:
            E += var1;
            if (E > 20) {
               if (E > 200) {
                  E = 200;
               }

               m.e(E);
               break;
            }

            return;
         default:
            return;
      }

      this.n = true;
      E = 0;
   }

   private static void l(int var0) {
      boolean var1;
      var1 = true;
      label117:
      switch (y) {
         case 3:
            if (c == null) {
               c = new b[9];
               c[0] = new b(a[118], false);
               c[1] = new b(a[119], false);
               c[2] = new b(a[120], false);
               c[3] = new b(a[121], false);
               c[4] = new b(a[122], false);
               c[5] = new b(a[123], false);
               c[6] = new b(a[124], false);
               c[7] = new b(a[125], false);
               c[8] = new b(a[126], false);
            }
            break;
         case 6:
         case 7:
         case 8:
         case 9:
            a = new b(a[149], true);
            a = l.a(f.a(78), a[0], b - (b >> 2));
            break;
         case 13:
         case 20:
         case 22:
            if (b[1] < 2) {
               if (g != 39) {
                  a(f.a(95));
               } else {
                  a(f.a(94));
               }

               e();
               k = true;
            }
         case 1001:
            if (var0 == 0) {
               try {
                  m.a(f.a(65538), 44, false, 4);
                  f.a(f.a);
               } catch (Exception var3) {
               }

               if (y != 1001) {
                  if (b == null) {
                     b = new b(new short[][]{a[74], a[75], a[52], a[56], a[57], a[54], a[55], a[53]}, true);
                  }

                  if (m.a[g] != null) {
                     b(m.a[g][0] << 16, m.a[g][1] << 16);
                  }

                  Q = -1;
                  b.a(2, -1, false);
                  if (b == null) {
                     b = new b[16];
                     b[0] = new b(a[83], false);
                     b[1] = new b(a[84], false);
                     b[2] = new b(a[86], true);
                     b[3] = new b(a[85], false);
                     b[4] = new b(a[87], false);
                     b[6] = new b(a[91], false);
                     b[7] = new b(a[138], false);
                     b[8] = new b(a[139], false);
                     b[9] = new b(a[140], false);
                     b[10] = new b(a[141], false);
                     b[13] = new b(a[88], true);
                     b[14] = new b(a[12], true);
                     b[11] = new b(a[92], false);
                     b[12] = new b(a[89], true);
                     b[15] = new b(a[90], true);
                  }

                  if (a == null) {
                     a = new b[4];
                     a[0] = new b(a[93], false);
                     a[1] = new b(a[94], false);
                     a[2] = new b(a[95], false);
                     a[3] = new b(a[96], true);
                  }

                  new b(a[29], false);
                  m.l = new b(a[150], false);
                  if (m.n == null || m.m == null) {
                     m.n = new b(a[80], false);
                     m.m = new b(a[35], false);
                  }
               }
            }

            if (y == 1001) {
               var1 = false;
               if (var0 == 0) {
                  f.a(f.a);
               }

               a.a(var0);
            } else if (y == 20) {
               g();
            } else if (y == 22) {
               S = 0;

               for (int var2 = 1; var2 < m.A; var2++) {
                  if (m.a[var2] != null && (b[var2] == 1 || b[var2] == 0) && m.a[var2][4] == 3) {
                     F = m.a[var2][0] - (b >> 1) << 16;
                     G = m.a[var2][1] - (a >> 1) << 16;
                     if (F < 0) {
                        F = 0;
                     } else if (m.F > b && F >> 16 > m.F - b) {
                        F = m.F - b << 16;
                     }

                     if (G >> 16 < m.C) {
                        G = m.C << 16;
                     } else if (m.G > a && G >> 16 > m.G - a) {
                        G = m.G - a << 16;
                     }

                     k(5000);
                     break label117;
                  }
               }
            }
            break;
         case 1002:
            var1 = false;
            g.a(var0);
            break;
         case 1004:
            var1 = false;
            m.d(var0);
      }

      if (var1) {
         z = 12;
      } else {
         z++;
      }

      if (z >= 12) {
         f.c();
         s = y;
         c = null;
      }
   }

   private static void m(int var0) {
      int var1 = b;
      int var2 = a;
      f += var0;
      if (C < 2) {
         int var3 = 2 - C;
         C += var3;

         for (int var4 = 0; var4 < var3; var4++) {
            for (int var5 = 0; var5 < d.length; var5++) {
               if (d[var5] == null) {
                  d[var5] = new b(b[m.a(3)], true);
                  d[var5].f = 3000 + m.a(2000);
                  d[var5].g = m.a(b) << 16;
                  d[var5].h = a + m.a(30) << 16;
                  d[var5].i = m.a(5000) - 2500;
                  d[var5].j = -24500;
                  break;
               }
            }
         }
      } else if (C > 0) {
         for (int var6 = 0; var6 < d.length; var6++) {
            if (d[var6] != null) {
               d[var6].f -= var0;
               if (d[var6].f > 0) {
                  d[var6].g = d[var6].g + (var1 * d[var6].i * var0 >> 7);
                  d[var6].h = d[var6].h + (var2 * d[var6].j * var0 >> 8);
                  d[var6].j += 25 * var0;
                  d[var6].a(var0);
               } else {
                  C--;
                  d[var6] = null;
               }
            }
         }
      }
   }

   private static void n(int var0) {
      if (J > 0) {
         J -= var0;
         if (J <= 0) {
            H = 0;
            I = 0;
            J = 0;
         }
      }

      F = F + H * var0;
      G = G + I * var0;
      if (F < 0) {
         F = 0;
      } else if (m.F > b && F >> 16 > m.F - b) {
         F = m.F - b << 16;
      }

      if (G >> 16 < m.C) {
         G = m.C << 16;
      } else {
         if (m.G > a && G >> 16 > m.G - a) {
            G = m.G - a << 16;
         }
      }
   }

   public static final void c(int var0) {
      s = var0;
   }

   public static final void d(int var0) {
      s = 0;
      A = var0;
   }

   private static final void j() {
      if (A != -1 && c == 0) {
         B = A;
         a[B].a();
         A = -1;
         if (B == 0) {
            a[8] = a[B].h;
         }

         if (B != 1 && B != 0 && (B == 4 || B == 5)) {
            d.a(false);
            a[0] = 1;
         }

         d = 0;
         l.a = 0;
      }
   }

   private static final void k() {
      if (s != -1) {
         d = 0;
         t = c;
         c = s;
         s = -1;
         c();
         switch (c) {
            case 0:
               D = 0;
               d = 0;
               if (j) {
                  a(true);
                  j = false;
               }

               if (t == 16) {
                  b = true;
                  d.a(65539, -1, false);
               }

               if (B == 2 || B == 4 || B == 21) {
                  p();
               }
               break;
            case 2:
               d.a(65539, -1, false);
               D = 0;
               d = 0;
               break;
            case 3:
               f.b();
               f.b(14, 0);
               D = 0;
               d = 0;

               for (int var0 = 0; var0 < 9; var0++) {
                  c[var0].b(0);
               }

               r = 0;
               d.a(65539, -1, false);
               break;
            case 5:
               a[1] = 0;
            case 1000:
               d = 0;
               f.b();
               d.a(false);
               break;
            case 6:
            case 7:
            case 8:
            case 9:
               D = 0;
               d = 0;
               S = 0;
               if (c == 8) {
                  a[18].a();
               } else if (c == 6) {
                  a[16].a();
               } else if (c == 7) {
                  a[17].a();
               } else if (c == 9) {
                  a[19].a();
               }
               break;
            case 13:
               m.c = null;
               m.d = null;
               l();
               if (m.b) {
                  m.b = false;
                  if (a == 4) {
                     e(8);
                  } else {
                     e(22);
                  }
               } else {
                  d.a(65541, -1, false);
                  A();
               }
               break;
            case 14:
               d.a(false);
               f.b();
               i.a(f.a(26));
               break;
            case 15:
               d.a(true);
               f.b();
               a.a(0);
               break;
            case 16:
               i();
               break;
            case 18:
               d.a(true);
               f.b();
               break;
            case 20:
               if (b == 1) {
                  b.a();
               }
               break;
            case 21:
               S = 0;
               d = 0;
               a[21].a();
               break;
            case 22:
               f.b();
               f.b(14, 0);
               D = 0;
               d = 0;
               S = 0;
               break;
            case 23:
               d.a(false);
            case 1:
               a[1] = 0;
               D = 0;
               d = 0;
               e.a().a();
               f.b();
               break;
            case 24:
               a[1] = 0;
               break;
            case 1001:
               if (t == 0 || t == 17 || t == 1001) {
                  m.a(3);
               }

               if (a.d == 2) {
                  a.a.a();
               } else if (a.d == 4 || a.d == 5) {
                  m.c.a();
               } else if (a.d == 6) {
                  m.d.a();
               } else {
                  f.b();
                  f.b(9, 0);
               }

               d.a(65542, -1, false);
               break;
            case 1002:
               if (t == 0 || t == 17 || t == 1002) {
                  m.a(m.a[g][5]);
               }

               if (g.b == 2 || g.b == 3) {
                  m.c.a();
               } else if (g.b == 4) {
                  m.d.a();
               } else {
                  f.b();
                  f.b(9, 0);
               }

               d.a(65539, -1, false);
               break;
            case 1004:
               if (t == 0 || t == 17 || t == 1004) {
                  m.a(1);
               }

               m.f();
               if (m.aa == 13) {
                  m.b.a();
               }

               d.a(65543, -1, false);
         }

         E = 0;
         e.a().a();
      }
   }

   private static void l() {
      if (!c && !m) {
         ByteArrayOutputStream var0 = new ByteArrayOutputStream();
         DataOutputStream var1 = new DataOutputStream(var0);

         try {
            var1.writeByte(a);
            var1.writeByte(i);
            var1.writeInt(k);
            var1.writeInt(l);

            for (int var2 = 0; var2 < b.length; var2++) {
               var1.writeByte(b[var2]);
            }

            for (int var4 = 0; var4 < c.length; var4++) {
               var1.writeInt(c[var4]);
            }

            for (int var5 = 0; var5 < a.length; var5++) {
               var1.writeBoolean(a[var5]);
            }

            var1.writeByte(g);
            f.a("g", var0.toByteArray());
         } catch (Exception var3) {
            f.a("g", null);
         }
      }

      f.a(f.a);
   }

   private static void m() {
      for (int var0 = 0; var0 < b.length; var0++) {
         b[var0] = 0;
         c[var0] = 0;
      }

      for (int var1 = 0; var1 < a.length; var1++) {
         a[var1] = false;
      }

      a = 1;
      i = 0;
      k = 0;
      l = 0;
      g = 39;
      f.a("g", null);
   }

   private static void n() {
      label43: {
         b = new byte[m.A];
         c = new int[m.A];
         a = new boolean[33];
         byte[] var0;
         if ((var0 = f.a("g")) != null) {
            try {
               ByteArrayInputStream var1 = new ByteArrayInputStream(var0);
               DataInputStream var2;
               a = (var2 = new DataInputStream(var1)).readByte();
               i = var2.readByte();
               k = var2.readInt();
               l = var2.readInt();

               for (int var3 = 0; var3 < b.length; var3++) {
                  b[var3] = var2.readByte();
               }

               for (int var5 = 0; var5 < c.length; var5++) {
                  c[var5] = var2.readInt();
               }

               for (int var6 = 0; var6 < a.length; var6++) {
                  a[var6] = var2.readBoolean();
               }

               g = var2.readByte();
               break label43;
            } catch (Exception var4) {
            }
         }

         m();
      }

      f.a(f.a);
   }

   private static final void o() {
      int[] var0 = a[B].a(e.a().b());
      if (B == 0) {
         int var1 = a[0].h;
         if (a[0].h != a[8]) {
            String var2 = f.a()[var1][1];
            f.a(0, var2);
            a[8] = var1;
         }
      }

      if (var0 != null) {
         if (var0[0] == 1) {
            int var3;
            if ((var3 = var0[1]) > 0 && var3 < 26) {
               d(var3);
               if (a[var3] != null) {
                  a[var3].c(0);
               }
            }

            if (var3 == 103) {
               c(15);
            }

            if (var3 == 104) {
               c(16);
            }

            if (var3 == 105) {
               c(14);
            }

            if (var3 == 111) {
               a[6] = 0;
               a[7] = 2;
               a.a(4);
               c(18);
            }

            if (var3 == 109) {
               c(1);
            }

            if (var3 == 106) {
               l var5;
               f.b((var5 = a[B]).a(3));
               f.d(var5.a(3));
               f.c(65540, 1);
               a[3] = 1;
               r();
            }

            if (f.a().length > 1) {
               if (var3 == 100) {
                  f.c(a[0].h);
                  u();
                  y();
                  if (a.a(2)) {
                     c(18);
                     a[6] = 0;
                     a[7] = 1;
                  } else {
                     c(0);
                     d(1);
                  }
               }

               if (var3 == 101) {
                  f.c(a[6].h);
                  a[1] = 0;
                  c(23);
               }
            }

            if (var3 == 102) {
               if (a.a(3)) {
                  a[6] = 13;
                  c(18);
               } else if (b[1] == 0) {
                  e(3);
               } else if (a() && c() <= i) {
                  e(20);
               } else {
                  e(13);
               }
            }

            if (var3 == 112) {
               e(1004);
            }

            if (var3 == 113) {
               if (a[3] == 1) {
                  a[4] = 1001;
                  c(t, -1);
               } else {
                  e(1001);
               }
            }

            if (var3 == 108) {
               if (a[3] == 1) {
                  c(t, -1);
               } else {
                  c(t);
               }
            }
         }

         if (var0[0] == 0) {
            int var4;
            if ((var4 = var0[1]) == 5) {
               if ((B == 4 || B == 5) && a[3] == 1) {
                  c(0, d[B]);
               } else {
                  d(d[B]);
               }

               if (B == 5) {
                  d.a(65539, -1, false);
                  a[0] = 2;
               }
            }

            if (var4 == 13) {
               n = 0;
               p = 0;
               k = false;
               if (t == 1004) {
                  u = t;
                  d(25);
               } else if (t != 1001 && t != 1002) {
                  d.a(65539, -1, false);
                  c(0, 2);
               } else {
                  u = t;
                  d(24);
               }
            }

            switch (B) {
               case 1:
                  if (var4 == 2) {
                     if (f.d() == 0) {
                        f.d(3);
                     }
                  } else {
                     f.d(0);
                  }

                  c(1, 0);
                  return;
               case 2:
                  if (var4 == 6) {
                     d(3);
                     return;
                  }
                  break;
               case 3:
                  if (var4 == 2) {
                     e.a().a = true;
                     return;
                  }

                  d(2);
                  return;
               case 4:
               case 5:
               case 6:
               case 8:
               case 10:
               case 11:
               case 12:
               case 13:
               case 14:
               case 15:
               case 16:
               case 17:
               case 18:
               case 19:
               case 21:
               case 22:
               case 23:
               default:
                  break;
               case 7:
                  if (var4 == 1) {
                     d(5);
                  }
                  break;
               case 9:
                  if (var4 == 5) {
                     d(d[B]);
                     return;
                  }
                  break;
               case 20:
                  if (var4 == 7) {
                     d(d[B]);
                     return;
                  }

                  if (var4 == 2) {
                     m();
                     d(2);
                     return;
                  }
                  break;
               case 24:
               case 25:
                  if (var4 == 7) {
                     d(d[B]);
                     t = u;
                     c();
                     return;
                  }

                  if (var4 == 2) {
                     d.a(65539, -1, false);
                     c(0, 2);
                     return;
                  }
            }
         }
      }
   }

   private static final void o(int var0) {
      if (var0 > 0) {
         D += var0;
      }

      if (a[1] == 0) {
         a[1] = 25;
      } else if (a[1] == 25) {
         a = f.a(4);
         v();
         a[0] = 1;
         if (d == null) {
            b = new short[4][];
            b[0] = b.a(131166);
            b[1] = b.a(131091);
            b[2] = b.a(196659);
            b[3] = b.a(196627);
         }

         if (e == null) {
            e = new b[20];
            e[0] = a(131089);
            e[1] = a(196637);
            e[2] = a(131079);
            e[3] = a(196655);
            e[4] = a(196653);
            e[5] = a(131147);
            e[6] = a(131170);
            e[7] = a(196648);
            e[8] = a(131188);
            e[9] = a(131111);
            e[10] = a(131230);
            e[11] = a(131193);
            e[12] = a(131209);
            e[13] = a(131242);
            e[14] = a(196647);
            e[15] = a(131145);
            e[16] = a(196639);
            e[17] = a(131244);
            e[18] = a(196682);
            e[19] = a(196684);
         }

         if (d == null) {
            d = new b[5];
         }

         a[1] = 50;
      } else if (a[1] == 50) {
         n();
         a(false);
         m.g();
         d = 0;
         a[1] = 75;
      } else if (a[1] == 75) {
         w();
         a = new short[151][];
         a = new byte[151];
         b = new int[151];
         DataInputStream var1 = f.a(458785);

         try {
            for (int var2 = 1; var2 < 151; var2++) {
               b[var2] = var1.readInt();
            }

            var1.close();
         } catch (IOException var3) {
         }

         f.a(f.a);
         m.a();
         m.a(new b(new short[][]{b.a(131151)}, false));
         p();
         a[1] = 80;
      } else {
         if (a[1] == 80) {
            a[1] = 100;
            c(2);
         }
      }
   }

   private static void p() {
      int var0;
      if ((var0 = a - 1) < 0) {
         var0 = 0;
      }

      if (var0 > 2) {
         var0 = 2;
      }

      switch (var0) {
         case 0:
            a[128] = b.a(196781);
            a[127] = b.a(262146);
            a[128] = 2;
            a[127] = 2;
            break;
         case 1:
            a[130] = b.a(262192);
            a[129] = b.a(262189);
            a[130] = 2;
            a[129] = 2;
            break;
         case 2:
         default:
            a[131] = b.a(327691);
            a[131] = 2;
      }

      m.a(var0);
   }

   private static final void c(int var0, int var1) {
      a[4] = var0;
      a[5] = var1;
      a[1] = 0;
      c(17);
   }

   private static final void q() {
      if (a[1] == 0) {
         a[1] = 50;
      } else {
         if (a[4] == 0) {
            d(a[5]);
         } else {
            c(a[4]);
         }

         s();
      }
   }

   private static final void r() {
      if (a != null && a[5] != null) {
         int var0 = f.d();
         l var1;
         (var1 = a[5]).d(3, var0);
         (var1 = a[4]).d(3, var0);
      }
   }

   private static final void s() {
      ByteArrayOutputStream var0 = new ByteArrayOutputStream();
      DataOutputStream var1 = new DataOutputStream(var0);

      try {
         var1.writeInt(f.d());
         if (f.a().length > 1) {
            var1.writeInt(f.b());
         }
      } catch (Exception var3) {
      }

      f.a(true);
      f.a("s", var0.toByteArray());
      a[3] = 0;
      f.a(!m);
   }

   private static final void t() {
      byte[] var0 = f.a("s");
      f.d(3);
      if (var0 != null) {
         try {
            ByteArrayInputStream var1 = new ByteArrayInputStream(var0);
            DataInputStream var2;
            int var3;
            f.d(var3 = (var2 = new DataInputStream(var1)).readInt());
            f.b(var3);
            if (f.a().length > 1) {
               f.c(var2.readInt());
            }
         } catch (Exception var4) {
         }

         a[2] = 1;
      }

      if (f.b(7) != null) {
         a[2] = 1;
      }
   }

   public final void a(Graphics var1) {
      switch (c) {
         case 0:
            if (this.n) {
               if (B >= 2) {
                  f(var1);
               }

               a[B].a(var1, 0, 0);
               return;
            }
            break;
         case 1:
            g(var1);
            return;
         case 2:
            var1.setColor(16777215);
            var1.fillRect(0, 0, b, a);
            if (D > 3000) {
               if (a[1] != null) {
                  var1.drawImage(a[1], b >> 1, a >> 1, 3);
                  return;
               }

               if (a[3] != null) {
                  var1.drawImage(a[3], b >> 1, a >> 1, 3);
                  return;
               }

               String[] var10 = l.a(a, a[0], b);
               int var13 = (a >> 1) - (var10.length * a[0].b() >> 1);

               for (int var14 = 0; var14 < var10.length; var14++) {
                  a[0].a(var1, var10[var14], b >> 1, var13, 17);
                  var13 += a[0].b();
               }
            } else if (a != null && a[0] != null) {
               var1.drawImage(a[0], b >> 1, a >> 1, 3);
               return;
            }
            break;
         case 3:
            var1.setColor(5226992);
            var1.fillRect(0, 0, b, a);
            if (r == 7) {
               int var9 = (b >> 1) - D * b / 3300;
               c[8].a(var1, b >> 1, a >> 1);
               c[7].a(var1, var9, a >> 1);
               return;
            }

            if (r == 0) {
               int var8;
               if (D < 3300) {
                  var8 = (a >> 1) + (3300 - D) * a / 3300;
               } else {
                  var8 = a >> 1;
               }

               c[0].a(var1, b >> 1, var8);
               return;
            }

            c[r].a(var1, b >> 1, a >> 1);
            break;
         case 5:
         case 23:
         case 1000:
            int var7 = w + z;
            int var12 = x + 12;
            if (c == 23) {
               var7 = a[1];
               var12 = 100;
            }

            var1.setColor(5226992);
            var1.fillRect(0, 0, b, a);
            if (y == 3) {
               var1.drawImage(a[3], b >> 1, a >> 1, 3);
            } else if (c != null) {
               c.a(var1, b >> 1, a >> 1);
            }

            int var15 = a - (a >> 3) - 4;
            var1.setColor(16777215);
            var1.drawRect(25, var15, b - 50, 4);
            var1.setColor(16552004);
            int var16 = (b - 50 - 1) * var7 / var12;
            var1.fillRect(26, var15 + 1, var16, 3);
            l = true;
            return;
         case 6:
         case 7:
         case 8:
         case 9:
            if (this.n) {
               var1.setColor(5226992);
               var1.fillRect(0, 0, b, a);
               a.a(var1, b >> 1, a >> 1);
               int var2 = b >> 1;
               int var3 = a >> 1;
               int var4 = a.length;
               int var5 = a[0].b() + 2;
               var3 -= var5 * (var4 >> 1);

               for (int var6 = 0; var6 < var4; var6++) {
                  a[0].a(var1, a[var6], var2, var3, 65);
                  var3 += var5;
               }

               if (c == 7) {
                  m.a(var1, a[17], S);
               } else if (c == 6) {
                  m.a(var1, a[16], S);
               } else if (c == 9) {
                  m.a(var1, a[19], S);
               }

               this.n = false;
               return;
            }
            break;
         case 13:
         case 22:
            if (this.n) {
               if (h < 512) {
                  if (m.d) {
                     d(m.b.getGraphics());
                     c(m.b.getGraphics());
                     m.d = false;
                  }

                  var1.drawImage(m.b, 0, 0, 20);
                  a(var1, h * h << 8 >> 18, 0);
               } else {
                  d(var1);
                  if (c == 13) {
                     b(var1);
                  }

                  c(var1);
               }

               this.n = false;
               return;
            }
            break;
         case 14:
            e(var1);
            i.a(var1);
            return;
         case 15:
            e(var1);
            a.a(var1);
            return;
         case 16:
            e(var1);
            k.a(var1);
            return;
         case 17:
            return;
         case 18:
            e(var1);
            a.a(var1);
            return;
         case 20:
            h(var1);
            return;
         case 21:
            if (m.d) {
               f(m.b.getGraphics());
               m.d = false;
            }

            var1.drawImage(m.b, 0, 0, 20);
            m.a(var1, a[21], S);
            return;
         case 24:
            g(var1);
            return;
         case 1001:
            if (this.n) {
               a.a(var1);
               this.n = false;
               return;
            }
            break;
         case 1002:
            if (this.n) {
               g.a(var1);
               this.n = false;
               return;
            }
            break;
         case 1004:
            if (this.n) {
               m.d(var1);
               this.n = false;
               return;
            }
      }
   }

   private static void d(Graphics var0) {
      if (b == null) {
         var0.setColor(5232383);
         var0.fillRect(0, 0, b, a);
      } else {
         int var1 = F >> 16;
         int var2 = G >> 16;
         m.a(var0, 0, b, a, var1, var2);
         int var3 = 0;
         int var4 = 0;
         int var5 = 0;
         int var6 = 0;
         int var7 = 0;
         int var8 = 0;
         var5 = (var3 = b[9].f()) << 1;
         var7 = b[9].g();
         var8 = b[7].f();
         var6 = (var4 = b[7].g()) << 1;

         for (int var11 = 1; var11 < m.A; var11++) {
            if (m.a[var11] != null && m.a[var11][5] < a) {
               int var14 = m.a[var11][0] - var1;
               int var15 = m.a[var11][1] - var2;

               for (int var16 = 7; var16 <= 8; var16++) {
                  if (m.a[var11][var16] > 0 && m.a[m.a[var11][var16]] != null) {
                     boolean var9 = false | m.a(0, 0, b, a, var14 - var3, var15 - var4, var5, var6);
                     int var17;
                     int var18;
                     if (var16 == 8) {
                        var17 = 1;
                        var18 = m.a[m.a[var11][var16]][1] - var15 - var2;
                        var9 |= m.a(0, 0, b, a, var14 - var3, var15 + var18 - var4, var5, var6);
                     } else {
                        var17 = m.a[m.a[var11][var16]][0] - var14 - var1;
                        var18 = 1;
                        var9 |= m.a(0, 0, b, a, var14 + var17 - var3, var15 - var4, var5, var6);
                     }

                     if (var9) {
                        if (b[var11] != 0 && b[m.a[var11][var16]] != 0) {
                           if (var16 != 6 && var16 != 8) {
                              var0.setClip(var14, 0, var17, a);

                              for (int var41 = var14; var41 < var14 + var17; var41 += var8) {
                                 b[7].a(var0, var41, var15);
                              }
                           } else {
                              var0.setClip(0, var15, b, var18);

                              for (int var40 = var15; var40 < var15 + var18; var40 += var7) {
                                 b[9].a(var0, var14, var40);
                              }
                           }
                        } else if (var16 != 6 && var16 != 8) {
                           var0.setClip(var14, 0, var17, a);

                           for (int var39 = var14; var39 < var14 + var17; var39 += var8) {
                              b[8].a(var0, var39, var15);
                           }
                        } else {
                           var0.setClip(0, var15, b, var18);

                           for (int var19 = var15; var19 < var15 + var18; var19 += var7) {
                              b[10].a(var0, var14, var19);
                           }
                        }
                     }
                  }
               }
            }
         }

         int var29 = m.A;
         var29 += 20;
         var0.setClip(0, 0, b, a);

         for (int var12 = 1; var12 < var29; var12++) {
            int var13;
            if ((var13 = m.d[var12]) < 256 && m.a[var13] != null && m.a[var13][5] < a && b[var13] != 0) {
               int var32 = m.a[var13][0] - var1;
               int var34 = m.a[var13][1] - var2;
               if (m.a[var13][4] == 0 && m.a(0, 0, b, a, var32, var34, b[0])) {
                  b[0].a(var0, var32, var34);
               }
            }
         }

         int var31 = (M - F >> 16) + 11;
         int var33 = (N - G >> 16) + 1 + 4;
         boolean var35 = false;
         int var36 = 0;

         for (int var37 = 1; var37 < var29; var37++) {
            int var38;
            if ((var38 = m.d[var37]) >= 256) {
               int var42 = (var38 - 256) * 3;
               if (m.c[var42 + 0] != 0) {
                  int var20 = m.c[var42 + 1] - var1;
                  int var21 = m.c[var42 + 2] - var2;
                  if (!var35 && b != null && var36 <= var33 && var21 > var33) {
                     b.a(var0, var31, var33);
                     var35 = true;
                  }

                  var36 = var21;
                  if (m.a(0, 0, b, a, var20, var21, a[m.c[var42 + 0] - 1])) {
                     a[m.c[var42 + 0] - 1].a(var0, var20, var21);
                  }
               }
            } else if (m.a[var38] != null && m.a[var38][5] < a && m.a[var38][4] != 0) {
               int var43 = m.a[var38][0] - var1;
               int var44 = m.a[var38][1] - var2;
               switch (b[var38]) {
                  case 0:
                     if (m.a[var38][4] == 3) {
                        if (m.a(0, 0, b, a, var43, var44, b[13])) {
                           b[13].a(var0, var43, var44);
                        }
                     } else if (m.a(0, 0, b, a, var43, var44, b[3])) {
                        b[3].a(var0, var43, var44);
                     }
                     break;
                  case 1:
                     if (m.a[var38][4] == 2) {
                        if (m.a(0, 0, b, a, var43, var44, b[13])) {
                           b[13].a(var0, var43, var44);
                        }
                     } else if (m.a[var38][4] == 3) {
                        if (m.a(0, 0, b, a, var43, var44, b[13])) {
                           b[13].a(var0, var43, var44);
                        }
                     } else if (m.a(0, 0, b, a, var43, var44, b[2])) {
                        b[2].a(var0, var43, var44);
                     }
                     break;
                  case 2:
                  case 3:
                  case 4:
                  case 5:
                     if (var38 == 39) {
                        if (m.a(0, 0, b, a, var43, var44, b[15])) {
                           b[15].a(var0, var43, var44);
                        }
                     } else {
                        if (m.a[var38][4] == 2) {
                           if (m.a(0, 0, b, a, var43, var44, b[13])) {
                              b[13].a(var0, var43, var44);
                           }

                           if (m.a(0, 0, b, a, var43, var44, b[11])) {
                              b[11].a(var0, var43, var44);
                           }
                        } else if (m.a(0, 0, b, a, var43, var44, b[4])) {
                           b[4].a(var0, var43, var44);
                        }

                        if (m.a[var38][4] != 3 && b[var38] >= 2 && b[var38] <= 4) {
                           b[6].b(b[var38] - 2 + 1);
                           if (m.a(0, 0, b, a, var43, var44, b[6])) {
                              b[6].a(var0, var43, var44);
                           }
                        }
                     }
               }

               if (m.a[var38][4] == 3) {
                  if (b[var38] != 1 && b[var38] != 0) {
                     if (m.a(0, 0, b, a, var43, var44, b[12])) {
                        b[12].a(var0, var43, var44);
                     }
                  } else if (m.a(0, 0, b, a, var43, var44, b[14])) {
                     b[14].a(var0, var43, var44);
                  }
               }

               if (var38 != 39 && m.a[var38][4] == 2 && m.a(0, 0, b, a, var43, var44, b[11])) {
                  b[11].a(var0, var43, var44);
               }

               if (!var35 && b != null && var36 <= var33 && var44 > var33) {
                  b.a(var0, var31, var33);
                  var35 = true;
               }

               var36 = var44;
            }
         }

         if (!var35 && b != null) {
            b.a(var0, var31, var33);
         }
      }
   }

   private static void e(Graphics var0) {
      l.a(var0, 0, 0, b, a, 16746538, 16774535, 10);
   }

   private static void f(Graphics var0) {
      int var1;
      int var2;
      if ((var2 = (var1 = a - a / 5) - 110) > 0) {
         var0.setColor(m.a[0]);
         var0.fillRect(0, 0, b, var2);
      }

      int var3;
      if ((var3 = var1 + 110) < a) {
         var0.setColor(m.a[3]);
         var0.fillRect(0, var3, b, a - var3);
      }

      l.a(var0, 0, var2, b, 137, m.a[0], m.a[1], 5);
      l.a(var0, 0, var1, b, 137, m.a[2], m.a[3], 5);
      int var4 = m.a[0].f();
      int var5 = m.a[0].d();
      int var6 = -var4 * (f % 4000) / 4000;

      while (var6 + var4 < 0) {
         var6 += var4;
      }

      while (var6 - var5 < b) {
         m.a[0].a(var0, var6, var1);
         var6 += var4;
      }

      if (m.a[1] != null) {
         var6 = -var4 * (f % 10000) / 10000;

         while (var6 + var4 < 0) {
            var6 += var4;
         }

         while (var6 - var5 < b) {
            m.a[1].a(var0, var6, var1);
            var6 += var4;
         }
      }

      if (C > 0) {
         for (int var7 = 0; var7 < d.length; var7++) {
            if (d[var7] != null) {
               d[var7].a(var0, d[var7].g >> 16, d[var7].h >> 16);
            }
         }
      }
   }

   private static final void g(Graphics var0) {
      int var1 = (b >> 1) - 21;
      int var2 = a - 12;
      var0.setColor(16777215);
      var0.fillRect(0, 0, b, a);
      if (a[1] <= 100) {
         var0.setColor(0);
         var0.drawRect(var1, var2, 42, 6);
         var0.fillRect(var1 + 2, var2 + 2, 39 * a[1] / 100, 3);
      }
   }

   private static final void u() {
      f.a(1, 44, null, 0);
      f.a(0, 46, null, 0);
      f.a(2, 47, null, 0);
      f.a(5, 48, null, 2);
      f.a(6, 49, null, 3);
      f.a(14, 18, null, 0);
      f.a(7, 50, null, 2);
      f.a(9, 51, f.a(65547), 2);
      f.a(13, 52, null, 2);
      f.a(200, 20, null, 0);
      f.a(201, 3, null, 0);
      f.a(202, 43, null, 0);
      f.a(203, 109, null, 2);
      f.a(204, 19, null, 0);
      f.a(205, 21, null, 0);
      f.a(3, 53, null, 1);
      f.a(8, 54, null, 4);
      f.a(11, 55, null, 2);
      f.a(12, 56, null, 0);
   }

   private static final void v() {
      a[0] = f.a(65544);
      a[1] = f.a(65545);
      a[3] = f.a(65546);
   }

   private static final void a(boolean var0) {
      if (a == null) {
         a = new l[26];
      }

      if (a == null) {
         a = f.a();
      }

      a[2] = new l();
      a[2].a(0, 9, 0);
      if (a[3] != null) {
         a[2].a(null, a[3], 1);
      } else {
         a[2].a(f.a(4), a[3], 1);
      }

      a[2].a(0, 0);
      a[2].a(6, 1);
      String var1;
      if ((var1 = a.a()) != null) {
         a[2].a(0, 0, var1, e[2], 111);
      }

      a[2].a(1, 0, f.a(5), e[10], 102);
      a[2].a(2, 0, f.a(15), e[17], 112);
      a[2].a(3, 0, f.a(7), e[3], 10);
      a[2].a(5, 0, f.a(8), e[13], 5);
      a[2].a(4, 0, a.a(), e[7], 103);
      if (f.b(5) != null) {
         a[2].a(6, 0, f.a(33), e[2], 104);
      }

      if (f.b(6) != null) {
         a[2].a(7, 0, f.a(34), e[16], 105);
      }

      a[2].a(8, 0, f.a(14), e[0], 22);
      a[2].b(f.e(), f.a());
      a[2].c(0);
      a[3] = new l();
      a[3].a(1, 1, 3);
      a[3].a(2, 0);
      a[3].a(7, 1);
      a[3].a(0, 1, f.a(13), null, -1);
      a[3].a(f.a(49), null, 1);
      a[3].b(f.e(), f.a());
      if (a[4] == null) {
         a[4] = new l();
      }

      c();
      a[5] = new l();
      d[5] = 2;
      a[5].a(0, 8, 0);
      a[5].a(0, 0);
      a[5].a(5, 1);
      a[5].a(f.a(8), null, 1);
      a(a[5]);
      if (f.a().length > 1) {
         a[5].a(7, 0, f.a(11), e[4], 6);
      }

      a[5].b(f.e(), f.a());
      a[22] = new l();
      a[22].a(1, 3, 0);
      a[22].a(f.a(14), null, 1);
      if (f.b(10) == null) {
         a[22].a(0, 1, f.a(23), null, -1);
      } else {
         a[22].a(0, 1, f.a(24), null, -1);
      }

      a = b.a(131249, 0, 1);
      a[22].a(1, 1, null, new Image[]{a}, -1);
      a[22].a(2, 1, f.a(25), null, -1);
      a[22].a(5, 1);
      d[22] = 2;
      a[22].b(f.e(), f.a());
      if (var0) {
         w();
      }
   }

   private static final void w() {
      if (f.a().length > 1) {
         String[][] var0 = f.a();
         a[6] = new l();
         d[6] = 5;
         a[6].a(0, var0.length, 0);
         a[6].a(0, 0);
         a[6].a(5, 1);
         a[6].a(f.a(11), null, 1);

         for (int var1 = 0; var1 < var0.length; var1++) {
            a[6].a(var1, 0, var0[var1][0], null, 101);
         }

         a[6].b(f.e(), f.a());
         a[7] = new l();
         a[7].a(1, var0.length, 0);
         a[7].a(1, 0);
         a[7].a(0, 1, f.a(12), null, -1);
         a[7].b(f.e(), f.a());
      }

      x();
      a[10] = new l();
      a[10].a(0, 5, 0);
      a[10].a(f.a(7), null, 1);
      a[10].a(0, 0, f.a(85), null, 11);
      a[10].a(1, 0, f.a(88), null, 12);
      a[10].a(2, 0, f.a(86), null, 13);
      a[10].a(3, 0, f.a(87), null, 14);
      a[10].a(4, 0, f.a(89), null, 15);
      a[10].a(0, 0);
      a[10].a(5, 1);
      d[10] = 2;
      a[10].b(f.e(), f.a());
      a[10].c(0);
      a[11] = new l();
      a[11].a(1, 1, 0);
      a[11].a(f.a(85), null, 1);
      String var2 = f.a(79);
      var2 = var2 + "\\n\\n" + f.a(80);
      a[11].a(0, 1, var2, null, 0);
      d[11] = 10;
      a[11].a(5, 1);
      a[11].b(f.e(), f.a());
      a[12] = new l();
      a[12].a(1, 1, 0);
      a[12].a(f.a(88), null, 1);
      a[12].a(0, 1, f.a(82), null, 0);
      d[12] = 10;
      a[12].a(5, 1);
      a[12].b(f.e(), f.a());
      a[13] = new l();
      a[13].a(1, 1, 0);
      a[13].a(f.a(86), null, 1);
      a[13].a(0, 1, f.a(83), null, 0);
      d[13] = 10;
      a[13].a(5, 1);
      a[13].b(f.e(), f.a());
      a[14] = new l();
      a[14].a(1, 1, 0);
      a[14].a(f.a(87), null, 1);
      a[14].a(0, 1, f.a(84), null, 0);
      d[14] = 10;
      a[14].a(5, 1);
      a[14].b(f.e(), f.a());
      a[15] = new l();
      a[15].a(1, 1, 0);
      a[15].a(f.a(89), null, 1);
      a[15].a(0, 1, f.a(81), null, 0);
      d[15] = 10;
      a[15].a(5, 1);
      a[15].b(f.e(), f.a());
      a[20] = new l();
      a[20].a(1, 1, 3);
      a[20].a(f.a(16), null, 1);
      a[20].a(0, 1, f.a(17), null, 0);
      d[20] = 5;
      a[20].a(2, 0);
      a[20].a(7, 1);
      a[20].b(f.e(), f.a());
      a[21] = a(null, f.a(90));
      a[21].a(2, 0);
      a[21].a(7, 1);
      a[9] = new l();
      a[9].a(1, 3, 3);
      a[9].a(0, 1, f.a(140), null, -1);
      a[9].a(5, 1);
      d[9] = 2;
      a[9].b(f.e(), f.a());
      a[24] = new l();
      a[24].a(1, 1, 3);
      a[24].a(f.a(10), null, 1);
      a[24].a(0, 1, f.a(136), null, 0);
      d[24] = 4;
      a[24].a(2, 0);
      a[24].a(7, 1);
      a[24].b(f.e(), f.a());
      a[25] = new l();
      a[25].a(1, 1, 3);
      a[25].a(f.a(10), null, 1);
      a[25].a(0, 1, f.a(137), null, 0);
      d[25] = 4;
      a[25].a(2, 0);
      a[25].a(7, 1);
      a[25].b(f.e(), f.a());
      r();
      f.b();
   }

   private static void x() {
      a[18] = a(null, "");
      a[17] = a(null, f.a(77));
      a[17].a(2, 0);
      a[17].a(7, 1);
      a[19] = a(null, f.a(138));
      a[19].a(2, 0);
      a[19].a(7, 1);
      a[16] = a(null, f.a(17));
      a[16].a(2, 0);
      a[16].a(7, 1);
   }

   private static final void a(l var0) {
      if (var0 != null) {
         l var1 = var0;
         String[] var10000 = new String[]{f.a(37), f.a(36)};
         var1.a(3, f.a(39), e[8], 0, 5, 106);
         var1.d(3, f.d());
         if (a[4] == var1 && (t == 1001 || t == 1002)) {
            a[4].a(6, 0, f.a(9), e[12], 113);
         }

         if (a[4] != var1) {
            var1.a(6, 0, f.a(16), e[11], 20);
         }
      }
   }

   public static final void c() {
      if (a != null && a[4] != null) {
         if (t == 0) {
            t = u;
         }

         a[4] = new l();
         d[4] = 2;
         a[4].a(0, 8, 0);
         a[4].a(0, 0);
         a[4].a(13, 1);
         a[4].a(f.a(51), null, 1);
         if (t != 0) {
            a[4].a(0, 0, f.a(6), e[1], 108);
         }

         a(a[4]);
         a[4].b(f.e(), f.a());
         r();
      }
   }

   private static final void y() {
      a = new Image[4];
      a[2] = b.a(131240, 0, 1);
      a = new l[26];
      d = new int[26];
      if (f.a().length > 1) {
         String[][] var0 = f.a();
         a[0] = new l();
         a[0].a(0, var0.length, 3);
         a[0].a(0, 0);

         for (int var1 = 0; var1 < var0.length; var1++) {
            a[0].a(var1, 0, var0[var1][0], null, 100);
         }

         a[0].a(10);
         a[0].b(a[0], a[1], a[1]);
         a[0].b(f.e(), f.a());
      }

      a[1] = new l();
      a[1].a(1, 2, 3);
      a[1].a(2, 0);
      a[1].a(7, 1);
      a[1].a(0, 1, null, new Image[]{a[2]}, -1);
      a[1].a(1, 1, f.a(42), null, -1);
      a[1].a(1);
      a[1].b(a[0], a[1], a[1]);
      a[1].b(f.e(), f.a());
   }

   private static final void z() {
      for (int var0 = 0; var0 < 151; var0++) {
         if (a[var0] != 0 && a[var0] != 1) {
            a[var0] = 0;
            a[var0] = null;
         }
      }

      b = null;
      b = null;
      m.l = null;
   }

   public static void e(int var0) {
      d.a(false);
      z();

      for (int var1 = 0; var1 < 151; var1++) {
         if (a[var1] != 2) {
            a[var1] = 0;
         }
      }

      switch (var0) {
         case 3:
            a[118] = 1;
            a[119] = 1;
            a[120] = 1;
            a[121] = 1;
            a[122] = 1;
            a[123] = 1;
            a[124] = 1;
            a[125] = 1;
            a[126] = 1;
         case 7:
         default:
            break;
         case 8:
            a[149] = 1;
            break;
         case 13:
         case 20:
         case 22:
            h = 0;
            m.d = true;
            a[74] = 1;
            a[75] = 1;
            a[52] = 1;
            a[80] = 1;
            a[35] = 1;
            a[150] = 1;
            a[29] = 1;
            a[83] = 1;
            a[84] = 1;
            a[86] = 1;
            a[87] = 1;
            a[91] = 1;
            a[85] = 1;
            a[88] = 1;
            a[92] = 1;
            a[12] = 1;
            a[89] = 1;
            a[90] = 1;
            a[138] = 1;
            a[139] = 1;
            a[140] = 1;
            a[141] = 1;
            a[93] = 1;
            a[94] = 1;
            a[95] = 1;
            a[96] = 1;
            a[55] = 1;
            a[54] = 1;
            a[53] = 1;
            a[57] = 1;
            a[56] = 1;
            a[97] = 1;
            break;
         case 1001:
            a[21] = 1;
            a[80] = 1;
            a[35] = 1;
            a[25] = 1;
            a[24] = 1;
            a[83] = 1;
            a[84] = 1;
            a[75] = 1;
            a[58] = 1;
            a[59] = 1;
            a[63] = 1;
            a[47] = 1;
            a[71] = 1;
            a[77] = 1;
            a[78] = 1;
            a[61] = 1;
            a[63] = 1;
            a[64] = 1;
            a[60] = 1;
            a[52] = 1;
            a[81] = 1;
            a[82] = 1;
            a[72] = 1;
            a[73] = 1;
            a[74] = 1;
            a[115] = 1;
            a[117] = 1;
            a[116] = 1;
            a[39] = 1;
            a[70] = 1;
            a[65] = 1;
            a[69] = 1;
            a[50] = 1;
            a[33] = 1;
            a[22] = 1;
            a[36] = 1;
            a[1] = 1;
            a[32] = 1;
            a[31] = 1;
            a[30] = 1;
            a[26] = 1;
            a[76] = 1;
            a[132] = 1;
            a[133] = 1;
            a[150] = 1;
            a[34] = 1;
            a[55] = 1;
            a[54] = 1;
            a[53] = 1;
            a[57] = 1;
            a[56] = 1;
            break;
         case 1002:
            a[4] = 1;
            a[3] = 1;
            a[7] = 1;
            a[6] = 1;
            a[10] = 1;
            a[9] = 1;
            a[40] = 1;
            a[148] = 1;
            a[41] = 1;
            a[42] = 1;
            a[43] = 1;
            a[44] = 1;
            a[45] = 1;
            a[46] = 1;
            a[2] = 1;
            a[47] = 1;
            a[79] = 1;
            a[48] = 1;
            a[49] = 1;
            a[37] = 1;
            a[38] = 1;
            a[51] = 1;
            a[69] = 1;
            a[62] = 1;
            a[80] = 1;
            a[150] = 1;
            a[28] = 1;
            a[21] = 1;
            a[34] = 1;
            a[81] = 1;
            a[82] = 1;
            a[67] = 1;
            a[36] = 1;
            a[66] = 1;
            a[68] = 1;
            a[13] = 1;
            a[14] = 1;
            a[15] = 1;
            a[16] = 1;
            a[17] = 1;
            a[50] = 1;
            a[65] = 1;
            a[24] = 1;
            a[32] = 1;
            a[31] = 1;
            a[30] = 1;
            a[70] = 1;
            a[27] = 1;
            a[23] = 1;
            if (m.a[g][5] == 0) {
               a[128] = 1;
               a[127] = 1;
            } else if (m.a[g][5] == 1) {
               a[130] = 1;
               a[129] = 1;
            } else {
               a[131] = 1;
            }

            a[18] = 1;
            a[19] = 1;
            a[20] = 1;
            a[5] = 1;
            a[8] = 1;
            a[11] = 1;
            break;
         case 1004:
            a[97] = 1;
            a[111] = 1;
            a[113] = 1;
            a[112] = 1;
            a[114] = 1;
            a[142] = 1;
            a[143] = 1;
            a[145] = 1;
            a[144] = 1;
            a[147] = 1;
            a[146] = 1;
            a[129] = 1;
            a[130] = 1;
            a[103] = 1;
            a[104] = 1;
            a[105] = 1;
            a[106] = 1;
            a[107] = 1;
            a[108] = 1;
            a[109] = 1;
            a[110] = 1;
            a[99] = 1;
            a[100] = 1;
            a[101] = 1;
            a[102] = 1;
            a[98] = 1;
            a[80] = 1;
            a[35] = 1;
            a[29] = 1;
      }

      x = 0;

      for (int var2 = 0; var2 < 151; var2++) {
         if (a[var2] == 1) {
            x++;
         }
      }

      z = 0;
      w = 0;
      v = 0;
      l = false;
      y = var0;
      if (x == 0) {
         c(y);
      } else {
         c(1000);
      }
   }

   public static int d() {
      switch (y) {
         case 1001:
            if (g > 0) {
               return m.a[g][2];
            }

            return m.a[1][2];
         case 1002:
            if (g > 0) {
               return m.a[g][3];
            }

            return m.a[1][3];
         default:
            return -1;
      }
   }

   public static l a(String var0, String var1) {
      l var2;
      (var2 = new l()).a(1, 2, 0);
      if (var0 != null) {
         var2.a(var0, null, 1);
      }

      var2.a(1, 1, var1, null, -1);
      var2.a(2);
      var2.a(1, 0);
      var2.b(a[0], a[1], a[1]);
      a(var2, 5, a >> 2, b - 10, a >> 1);
      return var2;
   }

   public static void d() {
      a = new l();
      a.a(1, 0, 0);
      a.a("", null, 1);
      a.a(8);
      a.a(0, e(), b, a);
      a.b(a[1], null, null);
      o = a[1].b() + 10 + 2;
      a.c = 0;
      n = 0;
      p = 0;
   }

   public static void a(String var0) {
      a.a(var0, null, 1);
      a.a(0, e(), b, a);
      a.c = 0;
   }

   public static final void e() {
      p = 0;
      n = 1;
   }

   public static final void f() {
      if (n == 1 || n == 2) {
         n = 3;
      }
   }

   public static final void b(Graphics var0) {
      if (n != 0) {
         a(var0, a, n != 2 ? p >> 2 : 255);
      }
   }

   public static final int e() {
      return a - f.c() - o;
   }

   public static final void f(int var0) {
      switch (n) {
         case 0:
            return;
         case 1:
            p += var0;
            if (p > 1020) {
               p = 0;
               n = 2;
            }
            break;
         case 2:
            if (p != 0) {
               p += var0;
               if (p > 256) {
                  p = 0;
               }
            }
            break;
         case 3:
            p -= var0;
            if (p < 0) {
               p = 0;
               n = 0;
            }
      }

      a.a(var0);
   }

   public static final void a(Graphics var0, l var1, int var2) {
      if (var2 != 0) {
         int var3 = var1.f;
         int var4 = o;
         int var5 = var1.d;
         int var6 = var1.e - 5;
         m.i.a(0, 0, false);
         m.i.b(0);
         short var7 = m.i.a()[m.i.a() + 4];
         var0.setClip(0, 0, b, a);
         int var8 = 0;
         if (var2 != 255) {
            switch (n) {
               case 1:
                  var8 = b - (b * var2 >> 8);
                  break;
               case 3:
                  var8 = -b + (b * var2 >> 8);
            }
         }

         if (n == 2 && p != 0) {
            var4 = (var4 >> 1) + (Math.abs(p - 128) * var4 >> 8);
            var2 = 254;
         }

         var0.setColor(16777215);
         var0.fillRect(var8 + var5, var6 + 1, var3, var4 - 1);
         int var9 = var5 + var3;

         for (int var10 = var5; var10 < var9; var10 += var7) {
            if (var10 + var7 > var9) {
               var10 = var9 - var7;
            }

            m.i.b(0);
            m.i.a(var0, var8 + var10, var6);
            m.i.b(4);
            m.i.a(var0, var8 + var10, var6 + var4);
         }

         if (var2 == 255) {
            var0.setClip(0, 0, b, a);
            var1.a(var0);
         }
      }
   }

   public static final void g(int var0) {
      f(var0);
      switch (b) {
         case 0:
            T += var0;
            if (T > 500) {
               p(1);
            }
            break;
         case 1:
            T += var0;
            b.a(var0);
            break;
         case 2:
            T += var0;
            if (T > 1000) {
               p(3);
            }

            c.a(var0);
            break;
         case 3:
            T += var0;
            c.a(var0);
            break;
         case 4:
            T += var0;
            if (T > 1000) {
               p(1);
            }

            c.a(var0);
            break;
         case 5:
            T += var0;
            if (T > 500) {
               c(13);
            }
            break;
         default:
            b.a(var0);
      }

      f(var0);
   }

   private static final void h(Graphics var0) {
      if (m.d) {
         d(m.b.getGraphics());
         m.d = false;
      }

      var0.drawImage(m.b, 0, 0, 20);
      switch (b) {
         case 2:
            m.a(var0, c, 1001);
            break;
         case 3:
            m.a(var0, c, T);
            break;
         case 4:
            m.a(var0, c, 10001 - T);
            break;
         default:
            m.a(var0, b, 1001);
      }

      b(var0);
   }

   private static final void p(int var0) {
      e();
      a(f.a(a(b.h)));
      if (var0 == 3) {
         c.a();
      } else if (var0 == 1) {
         b.a();
      }

      T = 0;
      b = (byte)var0;
   }

   public static final void h(int var0) {
      switch (var0) {
         case 0:
            l = g.a(l, 1);
            break;
         case 1:
            l = g.a(l, 2);
            break;
         case 2:
            l = g.a(l, 4);
            break;
         case 3:
            l = g.a(l, 8);
            break;
         case 4:
            l = g.a(l, 16);
            break;
         case 5:
            l = g.a(l, 32);
            break;
         case 6:
            l = g.a(l, 64);
            break;
         case 7:
            l = g.a(l, 128);
            break;
         case 8:
            l = g.a(l, 256);
      }

      k++;
   }

   private static final int a(int var0) {
      switch (var0) {
         case 0:
            return 60;
         case 1:
            return 62;
         case 2:
            return 64;
         case 3:
            return 68;
         case 4:
            return 66;
         case 5:
            return 70;
         case 6:
            return 72;
         case 7:
            return 76;
         case 8:
            return 74;
         default:
            return 0;
      }
   }

   public static final void g() {
      m.d = true;
      b = new l();
      b.b = 9688060;
      b.a(0, 9, 0);
      b.a(f.a(58), null, 1);
      b.b(a[0], null, null);
      if (!g.a(l, 1)) {
         b.a(0, 0, f.a(59), a(393362), 0);
      } else if (a >= 2 && !g.a(l, 128)) {
         b.a(7, 0, f.a(75), a(393368), 7);
      }

      if (!g.a(l, 2)) {
         b.a(1, 0, f.a(61), a(393364), 1);
      } else if (!g.a(l, 4)) {
         b.a(2, 0, f.a(63), a(393356), 2);
      }

      if (!g.a(l, 8)) {
         b.a(3, 0, f.a(67), a(393360), 3);
      }

      if (!g.a(l, 16)) {
         b.a(4, 0, f.a(65), a(393366), 4);
      } else if (!g.a(l, 64)) {
         b.a(6, 0, f.a(71), a(393354), 6);
      }

      if (a >= 2) {
         if (!g.a(l, 32)) {
            b.a(5, 0, f.a(69), a(393370), 5);
         } else if (a >= 3 && !g.a(l, 256)) {
            b.a(8, 0, f.a(73), a(393358), 8);
         }
      }

      b.a(2);
      b.c(0);
      int var0 = b.h;
      U = b.h;
      a(f.a(a(var0)));
      int var1 = a >> 1;
      int var2 = 0;
      var2 = e() - 5;
      System.out.println("remainingSpaceforUnlockBox = " + var2);
      if (var2 < var1) {
         var1 = var2;
      }

      int var3 = var2 == var1 ? 0 : var2 - var1 >> 1;
      a(b, 5, var3, b - 10, var1);
      b.a(201, 0);
      b.a(-1, 1);
      p(1);
   }

   public static void c(Graphics var0) {
      int var1 = c();
      if (m == -1 || m % 2000 > 1000) {
         m.a(var0, i, var1, false, m.l);
      }
   }

   public static void i(int var0) {
      if (!c) {
         a.a(-1, new int[]{var0}, "");
      }
   }

   public static void j(int var0) {
      int var1;
      if ((var1 = b[g] - 2 + 1) < 0) {
         var1 = 0;
      }

      byte var2 = 0;
      if (var0 == 0) {
         if ((var2 = m.a(m.d(), m.N, m.c())) > var1) {
            i -= var1;
            i += var2;
            b[g] = (byte)(2 + var2 - 1);
         }

         j += var2;
         i(m.d());
         int var3 = 0;
         if ((var3 = 0 + m.d() * 5) > c[g]) {
            c[g] = var3;
            int var4 = 0;

            for (int var5 = 0; var5 < c.length; var5++) {
               var4 += c[var5];
            }

            if (!c) {
               a.a(0, new int[]{var4}, "");
            }
         }
      } else if (var0 == 1) {
         if ((var2 = m.a(m.b(), m.N, m.a())) > var1) {
            i -= var1;
            i += var2;
            b[g] = (byte)(2 + var2 - 1);
         }

         j += var2;
         int var7 = 0;
         int var9;
         i(var9 = (var7 = 0 + m.L * 1) + m.b() * 5 + m.I * 10 + m.J * 15 + m.K * 20 + g.f * 10);
         if (var9 > c[g]) {
            c[g] = var9;
            int var10 = 0;

            for (int var11 = 0; var11 < c.length; var11++) {
               var10 += c[var11];
            }

            if (!c) {
               a.a(0, new int[]{var10}, "");
            }
         }
      } else if (var0 == 2 && (var2 = m.a(m.b(), m.N, m.a())) > 0) {
         b[g] = 5;
      }

      m = -1;
      p = 0;
      n = 0;
      if (a() && c() <= i) {
         e(20);
      } else {
         q(var2);
         e(13);
      }

      if (b != null) {
         b.a(2, -1, false);
      }

      Q = -1;
   }

   private static final void q(int var0) {
      if (!a[27] && var0 != 0 && m.a[g][9] != 0 && m.a[m.a[g][9]][4] == 2 && m.a[g][9] != 39) {
         a(f.a(105));
         e();
         a[27] = true;
      } else if (b[1] < 2) {
         if (g != 39) {
            a(f.a(95));
         } else {
            a(f.a(94));
         }

         e();
         k = true;
      } else {
         if (!a[12] && i >= 1 && i < 5) {
            a(f.a(f.a(96), new String[]{Integer.toString(c() - i)}));
            e();
            a[12] = true;
            m = 1;
         }
      }
   }

   public static final b a(int var0) {
      if (var0 != -1) {
         int var1 = var0;
         if (var0 == 131188) {
            var1 = 131111;
         } else if (var0 == 196682) {
            var1 = 196684;
         } else if (var0 == 196647) {
            var1 = 131145;
         }

         return new b(b.a(new int[]{var0, var0, var0, var1}), false);
      } else {
         return null;
      }
   }

   public static final void a(Graphics var0, int var1, int var2) {
      byte var3 = 0;
      short var4 = 0;
      byte var5 = 20;
      byte var6 = 3;
      if (var2 == 1) {
         var6 = 2;
         var5 = 40;
         var4 = 256;
      } else if (var2 == 2) {
         var6 = 10;
         var5 = 10;
         var4 = 24;
      } else if (var2 == 3) {
         var4 = 43;
         var3 = 1;
      } else if (var2 == 4) {
         var6 = 2;
         var5 = 14;
         var4 = 18;
      }

      int var7 = b;
      int var8 = a;
      int var9 = 0;
      int var10 = var4;
      var0.setColor(5226992);
      switch (var3) {
         case 0:
            for (byte var15 = 0; var15 < a; var15 += 5) {
               var10 += var6;
               var9 = var1 * (var7 + (m.b(var10) * var5 >> 10)) >> 8;
               int var12 = var7 - var9;
               var0.fillRect(0, var15, var12, 5);
            }
            break;
         case 1:
            for (byte var11 = 0; var11 < b; var11 += 4) {
               var9 = var1 * (var8 + (m.b(++var10) * 60 >> 10)) >> 8;
               var0.fillRect(var11, var9, 4, var8 - var9);
            }
      }
   }

   private static final void A() {
      f.b();
      if (c == 22) {
         f.b(14, 0);
      } else {
         f.b(9, 0);
         if (Q == -1 && g < 39 && m.a[g][4] > 0) {
            f.b(205, 0);
         }
      }
   }

   private static final void r(int var0) {
      switch (var0) {
         case 0:
            if (Q == -1 && m.a[g][9] > 0 && (b[g] >= 2 || b[g] < 2 && b[m.a[g][9]] >= 2)) {
               M = m.a[g][0] << 16;
               N = m.a[g][1] << 16;
               g = m.a[g][9];
               b.a(1, -1, false);
               Q = 3;
               A();
               k(1024);
               if (n != 0 && k) {
                  a(f.a(94));
                  return;
               }
            }
            break;
         case 1:
            if (Q == -1 && m.a[g][7] > 0 && (b[g] >= 2 || b[g] < 2 && b[m.a[g][7]] >= 2)) {
               M = m.a[g][0] << 16;
               N = m.a[g][1] << 16;
               g = m.a[g][7];
               b.a(0, -1, false);
               Q = 1;
               A();
               k(1024);
               if (n != 0 && k) {
                  a(f.a(95));
                  return;
               }
            }
            break;
         case 2:
            if (Q == -1 && m.a[g][6] > 0 && (b[g] >= 2 || b[g] < 2 && b[m.a[g][6]] >= 2)) {
               M = m.a[g][0] << 16;
               N = m.a[g][1] << 16;
               g = m.a[g][6];
               b.a(0, -1, false);
               Q = 0;
               A();
               k(1024);
               return;
            }
            break;
         case 3:
            if (Q == -1 && m.a[g][8] > 0 && (b[g] >= 2 || b[g] < 2 && b[m.a[g][8]] >= 2)) {
               M = m.a[g][0] << 16;
               N = m.a[g][1] << 16;
               g = m.a[g][8];
               b.a(1, -1, false);
               Q = 2;
               A();
               k(1024);
               return;
            }
            break;
         case 4:
            if (Q == -1 && g < 39 && m.a[g][4] > 0) {
               n = 0;
               p = 0;
               k = false;
               if (b[g] >= 2) {
                  m.d = true;
                  c(21);
                  return;
               }

               e(1001);
            }
      }
   }

   private static final void B() {
      int var0;
      if ((var0 = a[1]) == 0) {
         b = f.e();
         a = f.a();
      } else if (var0 == 10) {
         t();
         u();
         a = f.a();
      } else if (var0 == 20) {
         try {
            b.a();
         } catch (Exception var6) {
         }
      } else if (var0 == 30) {
         f.a(65548);
         a = new Font[3];
         a[0] = Font.getFont(a[0][0], a[0][1], a[0][2]);
         a[1] = Font.getFont(a[1][0], a[1][1], a[1][2]);
         a[2] = Font.getFont(a[2][0], a[2][1], a[2][2]);
      } else if (var0 == 40) {
         short[] var1 = b.a(196635);
         short[] var2 = b.a(131172);
         b var3 = new b(new short[][]{var1, var2, null}, false);
         var1 = b.a(196673);
         var2 = b.a(196695);
         b var4 = new b(new short[][]{var1, var2, null}, false);
         l.a(var3, var4);
      } else if (var0 != 50) {
         if (var0 == 60) {
            a = new c[4];
            Image var8 = f.a(65549);
            Image var10 = f.a(131072);

            try {
               a[0] = new c(var8, f.a(65536), a[0], 0, 0);
               a[1] = new c(var10, f.a(65537), a[1], 0, 0);
               a[3] = new c(null, null, a[1], 0, -1);
            } catch (Exception var5) {
            }

            l.a(a[0], a[0], a[0]);
         } else if (var0 != 70) {
            if (var0 == 80) {
               y();
            } else if (var0 == 90) {
               d();
            }
         }
      }

      a[1] = a[1] + 10;
      if (a[1] >= 100) {
         if (f.a().length > 1 && a[2] == 0) {
            d(0);
            return;
         }

         if (a.a(2)) {
            m = true;
            c(18);
            a[6] = 0;
            a[7] = 1;
            return;
         }

         d(1);
      }
   }

   public static void a(l var0, int var1, int var2, int var3, int var4) {
      var0.a(var1, var2, var3, var4);
   }
}
