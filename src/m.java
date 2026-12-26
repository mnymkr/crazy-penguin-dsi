import java.io.DataInputStream;
import java.io.IOException;
import java.util.Random;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;

public final class m {
   public static Image a;
   private static Image e;
   private static Image f;
   public static b a;
   public static int a;
   public static int b;
   public static int c = 10;
   public static int d = 10;
   public static int e;
   public static int f;
   public static int g;
   public static int h;
   public static int i;
   public static int j;
   public static boolean a;
   public static int k;
   public static int l;
   public static int m;
   public static int n;
   public static int o;
   public static int p;
   public static int q;
   public static int r;
   public static int s;
   public static int t;
   public static short[][] a;
   public static boolean b;
   public static b b;
   public static b c;
   public static b d;
   public static byte a;
   public static b e;
   public static b f;
   public static int u;
   public static int v;
   public static int w;
   public static int x;
   public static int y;
   public static int z;
   public static b g;
   public static b h;
   private static int[] e;
   private static int ae = (int)System.currentTimeMillis();
   private static short[] c;
   private static short[] d;
   private static boolean e = false;
   public static b[] a;
   public static int[] a;
   public static int A = 40;
   public static int[] b = new int[6];
   public static int B;
   public static int C;
   public static int D;
   public static int E;
   public static int F;
   public static int G;
   private static byte[] a;
   public static int[][] a;
   public static int[] c;
   public static int[] d;
   public static short[] a;
   public static b i;
   public static b[] b;
   private static final int[] f = new int[]{0, 0, 0, 62, 66, 67, 14, 68, 15, 13, 0, 0, 0, 0, 0, 2};
   public static int H;
   public static boolean[] a;
   public static int I;
   public static int J;
   public static int K;
   public static int L;
   public static boolean c = false;
   public static int M;
   public static int N;
   public static int O;
   public static short[] b;
   public static int P;
   public static int Q;
   public static int R;
   public static int S;
   public static int T;
   public static int U;
   public static int V;
   public static int W;
   public static int X;
   public static int Y;
   private static int af;
   private static int ag;
   private static int ah;
   private static int ai;
   private static int aj;
   private static int ak;
   private static int al;
   private static int am;
   private static int an;
   private static int ao;
   private static b[] d = new b[50];
   private static final int[][] b = new int[][]{
      {0, 0, 0},
      {70, 750, 0},
      {51, 2000, 1},
      {65, 900, 0},
      {0, 1500, 1},
      {69, 1500, 1},
      {50, 1500, 0},
      {0, 900, 0},
      {36, 1500, 0},
      {33, 600, 0},
      {32, 600, 0},
      {31, 800, 0},
      {30, 800, 0},
      {27, 500, 0},
      {23, 800, 0},
      {24, 700, 0},
      {26, 1400, 0},
      {16, 1500, 0},
      {17, 1500, 0},
      {70, 750, 0},
      {5, 1500, 0},
      {8, 1500, 0},
      {11, 1500, 0}
   };
   private static int ap;
   private static b[] e;
   public static l a;
   public static int Z;
   private static int aq;
   public static int aa;
   private static int ar;
   private static int as;
   private static int at;
   private static int au;
   private static byte[] b;
   private static int av;
   private static int aw;
   private static int ax;
   private static int ay;
   private static boolean f;
   private static final int[] g = new int[]{0, 2500, 125, 0, 1000, 2500, 300, 400, 0, 0, 2500, 900, 0, 0, 0, 600};
   private static int az;
   private static boolean g;
   public static l b;
   private static int aA;
   private static int aB;
   private static int aC;
   private static String f;
   private static String g;
   private static String h;
   private static String i;
   private static String j;
   private static String k;
   private static String l;
   public static b[] c;
   public static byte b;
   public static int ab;
   public static Image b;
   public static boolean d;
   public static b j;
   public static b k;
   public static Image c;
   public static Image d;
   public static l c;
   public static l d;
   public static int ac;
   private static boolean h;
   public static int ad;
   public static String a;
   public static String b;
   public static String c;
   public static String d;
   public static String e;
   public static b l;
   public static b m;
   public static b n;
   public static b o;

   private static void e(Graphics var0) {
      var0.setColor(0);
      var0.drawLine(u - q, v - r, u - q, w - r);
      if (a == 0) {
         f.a(var0, f.g - q, f.h - r);
      } else {
         e.a(var0, f.g - q, f.h - r);
      }
   }

   private static void f(int var0) {
      if (a == 0) {
         f.a(var0);
      } else {
         e.a(var0);
      }
   }

   private static final void f(Graphics var0) {
      if (g != null) {
         if (h.g != 0 && h.h != 0) {
            int var1 = g.g + (h.g - g.g) * h.i / h.j;
            int var2;
            var2 = (var2 = g.h + (h.h - g.h) * h.i / h.j) + (b((h.i << 7) / h.j) * -64 >> 10);
            h.a(var0, var1 - q, var2 - r);
            return;
         }

         g.a(var0, g.g - q, g.h - r);
      }
   }

   private static final void g(int var0) {
      if (g != null) {
         g.a(var0);
         h.a(var0);
         if (h.g != 0 && h.h != 0) {
            h.i += var0;
            if (h.i > h.j) {
               g.g = h.g;
               g.h = h.h;
               h.g = h.h = h.j = h.i = 0;
               return;
            }
         } else {
            int var1 = g.g;
            int var2 = g.h;
            int var3 = c;
            int var4 = d;
            int var5 = (a.g >> 16) - (var3 >> 1);
            int var6 = (a.h >> 16) - (var4 >> 1);
            if (b(var1 / B, var2 / C + 1) == a.a) {
               a(false);
               return;
            }

            if (a(var5, var6, var3, var4, var1, var2, g)) {
               a(true);
            }
         }
      }
   }

   private static final void a(boolean var0) {
      if (var0) {
         int var1 = c >> 1;
         int var2 = d >> 1;
         int var3 = (a >> 16) + var1 - g.g;
         int var4 = (b >> 16) + var2 - g.h;
         int var5 = d(var3 * var3 + var4 * var4) | 1;
         int var6 = (var3 << 8) / var5;
         int var7 = (var4 << 8) / var5;
         int var8 = e;
         int var9 = f;
         int var10 = (e * var6 >> 8) + (f * var7 >> 8);
         e = (-2 * (var10 * var6 >> 8) + var8) / 100 * 75;
         f = (-2 * (var10 * var7 >> 8) + var9) / 100 * 75;
         a.g = a;
         a.h = b;
      }

      z--;
      int var11 = g.g;
      int var12 = g.h;
      boolean var14 = false;

      for (int var15 = 0; var15 < 6; var15++) {
         int var13 = var15 * 2;
         if (e[var13 + 0] != 0 && e[var13 + 1] != 0) {
            h.g = e[var13 + 0];
            h.h = e[var13 + 1];
            h.i = 0;
            int var17 = a(h.g - g.g, h.h - g.h);
            h.j = var17 << 3;
            e[var13 + 0] = 0;
            e[var13 + 1] = 0;
            var14 = true;
            break;
         }
      }

      if (!var14) {
         a(10, 1);
         switch (x) {
            case 1:
               c(var11, var12, 20);
               break;
            case 2:
               c(var11, var12, 21);
               break;
            default:
               c(var11, var12, 22);
         }

         i(var11, var12);
         g = null;
      }

      if (var0) {
         if (i == 1) {
            i = 2;
            c(a.g >> 16, a.h >> 16, 2);
         }

         if (l == 1) {
            l = 0;
         }

         k++;
      }

      c(var11, var12, 3);
      c(var11, var12, 1);
      t();
      g++;
      if (g > 1) {
         int var16 = 8 | g << 8;
         c(var11, var12, var16);
      }

      a.a(3 + a(3), -1, false);
   }

   public static final void a() {
      m = B * 12 << 9;
      n = C * 12 << 9;
      a = DCTuxedo.a;
      g = null;
      if (f == null) {
         f = b.a(131270, 0, 1);
      }

      if (!e) {
         j();
      }

      new Random();
   }

   public static final int a(int var0) {
      ae = -1644122275 * ae + -1644122275;
      return var0 * (ae & 65535) >>> 16;
   }

   public static int a(int var0, int var1) {
      var1 = Math.abs(var1);
      int var2;
      return Math.max(var2 = Math.abs(var0), var1) + (Math.min(var2, var1) * 53 >> 7);
   }

   private static final void j() {
      if (!e) {
         e = true;
         c = new short[256];
         int var0 = 0;
         int var1 = 1024;

         int var2;
         for (var2 = 0; var2 < 64; var2++) {
            c[var2] = (short)var0;
            var1 -= var0 * 25 >> 10;
            var0 += var1 * 25 >> 10;
         }

         for (; var2 < 256; var2++) {
            if (var2 < 128) {
               c[var2] = c[63 - (var2 - 64)];
            } else {
               c[var2] = (short)(-c[var2 - 128]);
            }
         }

         d = new short[256];

         for (int var6 = 0; var6 < 256; var6++) {
            int var3 = var6 << 8;
            short var4 = 0;

            for (short var5 = 256; var5 != 0; var5 >>= 1) {
               if ((var4 ^= var5) * var4 > var3) {
                  var4 ^= var5;
               }
            }

            d[var6] = (short)var4;
         }
      }
   }

   public static final int b(int var0) {
      return c[var0 & 0xFF];
   }

   public static final int c(int var0) {
      return c[var0 + 64 & 0xFF];
   }

   public static int d(int var0) {
      if (var0 < 0) {
         return 0;
      } else {
         short[] var1 = d;
         if (var0 >= 65536) {
            if (var0 >= 16777216) {
               int var5;
               if (var0 >= 268435456) {
                  if (var0 >= 1073741824) {
                     var5 = var1[var0 >> 24] << 8;
                  } else {
                     var5 = var1[var0 >> 22] << 7;
                  }
               } else if (var0 >= 67108864) {
                  var5 = var1[var0 >> 20] << 6;
               } else {
                  var5 = var1[var0 >> 18] << 5;
               }

               if ((var5 = (var5 = var5 + 1 + var0 / var5 >> 1) + 1 + var0 / var5 >> 1) * var5 > var0) {
                  var5--;
               }

               return var5;
            } else {
               int var3;
               if (var0 >= 1048576) {
                  if (var0 >= 4194304) {
                     var3 = var1[var0 >> 16] << 4;
                  } else {
                     var3 = var1[var0 >> 14] << 3;
                  }
               } else if (var0 >= 262144) {
                  var3 = var1[var0 >> 12] << 2;
               } else {
                  var3 = var1[var0 >> 10] << 1;
               }

               if ((var3 = var3 + 1 + var0 / var3 >> 1) * var3 > var0) {
                  var3--;
               }

               return var3;
            }
         } else if (var0 >= 256) {
            int var2;
            if (var0 >= 4096) {
               if (var0 >= 16384) {
                  var2 = var1[var0 >> 8] + 1;
               } else {
                  var2 = (var1[var0 >> 6] >> 1) + 1;
               }
            } else if (var0 >= 1024) {
               var2 = (var1[var0 >> 4] >> 2) + 1;
            } else {
               var2 = (var1[var0 >> 2] >> 3) + 1;
            }

            if (var2 * var2 > var0) {
               var2--;
            }

            return var2;
         } else {
            return var1[var0] >> 4;
         }
      }
   }

   public static final int e(int var0) {
      int var1;
      int var2 = (var1 = var0 * var0 >> 12) * var0 >> 12;
      int[] var3 = b;
      return (
            ((-b[0] + var3[2]) * var0 >> 12)
                  + (((var3[0] << 1) - 5 * var3[1] + (var3[2] << 2) - var3[3]) * var1 >> 12)
                  + ((-var3[0] + 3 * (var3[1] - var3[2]) + var3[3]) * var2 >> 12)
               >> 1
         )
         + var3[1];
   }

   private static final void e(int var0, int var1) {
      int var2 = var0;
      byte var3 = 0;

      while (a[var0] == 127) {
         var0 += var1;
      }

      var3 = a[var0];
      if ((var1 == -1 || var1 == 1) && a(var3)) {
         var3 = a.h;
      }

      do {
         var0 -= var1;
         a[var0] = var3;
      } while (var0 != var2);
   }

   private static final void a(int var0, int var1, int var2, int var3, boolean var4) {
      if (var0 != 0 || var1 != 0 || var2 != 0 || var3 != 0) {
         int var5 = 0;
         int var6 = 0;
         int var7 = E - var3;
         int var8 = D - var1;
         int var9 = D * E;

         for (int var10 = 0; var10 < var9; var10++) {
            if (a[var10] == 127) {
               if (var5 < var0 && var6 < var2 || var5 < var0 && var6 >= var7 || var5 >= var8 && var6 < var2 || var5 >= var8 && var6 >= var7) {
                  if (var4) {
                     if (var6 < var2) {
                        a[var10] = a.a;
                     } else {
                        a[var10] = a.g;
                     }
                  } else {
                     a[var10] = a.g;
                  }
               } else if (var6 < var2) {
                  e(var10, D);
               } else if (var6 >= var7) {
                  e(var10, -D);
               } else if (var5 < var0) {
                  e(var10, 1);
               } else if (var5 >= var8) {
                  e(var10, -1);
               }
            }

            if (++var5 >= D) {
               var5 = 0;
               var6++;
            }
         }
      }
   }

   public static void a(DataInputStream var0, int var1, boolean var2, int var3) throws IOException {
      int var4 = 0;
      h = null;
      g = null;
      e = null;
      f = null;
      c = false;
      var0.read();
      var0.skip((long)(var1 * 4));
      int var13 = var0.readInt();
      var0.skip((long)var13);
      D = var0.read();
      E = var0.read();
      int var14 = 0;
      int var16 = 0;
      int var17 = 0;
      if (var3 == 1 || var3 == 2) {
         int var18 = DCTuxedo.b / 20 + 1;
         int var19 = DCTuxedo.a / 16 + 1;
         if (var18 > D) {
            if (var3 == 1) {
               var14 = var18 - D;
            } else if (var3 == 2) {
               var14 = var18 - D;
            }

            D = var18;
         }

         if (var19 > E) {
            if (var3 == 1) {
               var17 = var19 - E;
            } else if (var3 == 2) {
               var16 = var19 - E;
            }

            E = var19;
         }
      }

      int var72 = D * E;
      a = null;
      a = new byte[var72];
      int var73 = 0;
      int var20 = 0;

      for (int var5 = 0; var5 < var72; var5++) {
         if (var73 >= var14 && var73 < D - 0 && var20 >= var16 && var20 < E - var17) {
            byte var21 = var0.readByte();
            if (var1 != 44) {
               if (var21 == a.c && var1 < 44 && !g.a(DCTuxedo.l, 64)) {
                  var21 = a.b;
               }

               if (var21 == a.e || var21 == a.f) {
                  a(14, 0);
               }

               if (var21 == a.d) {
                  c = true;
               }
            }

            a[var5] = var21;
         } else {
            a[var5] = 127;
         }

         if (++var73 >= D) {
            var73 = 0;
            var20++;
         }
      }

      a(var14, 0, var16, var17, var3 == 2);
      short var74 = var0.readShort();
      b = null;
      b = new b[40];
      if (a == null) {
         a = new int[A][];
         c = new int[60];
         d = null;
         d = new int[A + 20];
      }

      for (int var30 = 0; var30 < var74; var30++) {
         switch (var0.read()) {
            case 0:
               int var37 = var0.read();
               int var44 = var0.read();
               int var54;
               int var63 = (var54 = var0.read()) >> 1 & 1;
               int var68 = var0.read();
               short var70 = var0.readShort();
               DCTuxedo.h = var63 == 1;
               DCTuxedo.e = var68 == 2;
               DCTuxedo.i = var54 == 1;
               DCTuxedo.d = var68 == 3;
               DCTuxedo.f = var68 == 4;
               N = var70;
               short var23 = var0.readShort();
               var0.read();
               if (var23 > 0) {
                  a = null;
                  a = new short[var23];
               }

               for (int var76 = 0; var76 < var23; var76++) {
                  a[var76] = var0.readShort();
               }

               if (var2) {
                  return;
               }

               if (DCTuxedo.e) {
                  B = 40;
                  C = 5;
                  F = B * D - 10;
                  G = C * E - 8;
               } else if (DCTuxedo.f) {
                  B = 40;
                  C = 40;
                  F = B * D;
                  G = C * E;
               } else {
                  B = 20;
                  C = 16;
                  m = B * 12 << 9;
                  n = C * 12 << 9;
                  F = B * D;
                  G = C * E;
               }

               o = var37 * B << 16;
               p = (var44 + var16) * C << 16;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 9:
            default:
               break;
            case 7:
               int var36 = var0.read() + var14;
               int var43 = var0.read() + var16;
               int var53 = var0.read();
               int var62 = var0.read();
               int var69;
               if ((var69 = a(var36, var43, 3)) != -1) {
                  b[var69].g += var53 << 16;
                  b[var69].h += var62 << 16;
               }
               break;
            case 8:
               int var35 = var0.read();
               int var42 = var0.read() + var14;
               int var52 = var0.read() + var16;
               a(var42, var52, 4 + var35);
               break;
            case 10:
               g.c = (var0.read() + var14) * B - (DCTuxedo.b >> 1);
               g.d = (var0.read() + var16) * C - (DCTuxedo.a >> 1);
               if (g.c < 0) {
                  g.c = 0;
               }

               if (g.d < 0) {
                  g.d = 0;
               }

               if (g.c > F - DCTuxedo.b) {
                  g.c = F - DCTuxedo.b;
               }

               if (g.d > G - DCTuxedo.a) {
                  g.d = G - DCTuxedo.a;
               }
               break;
            case 11:
               int var34 = var0.read() + var14;
               int var41 = var0.read() + var16;
               int var51 = var0.read() + var14;
               int var61 = var0.read() + var16;
               int var67 = var0.read();
               int var11 = var0.read();
               int var71;
               if ((var71 = a(var34, var41, 15)) != -1) {
                  b[var71].i = var51 << 16 | var67;
                  b[var71].j = var61 << 16 | var11;
               }
               break;
            case 12:
               int var40;
               x = (var40 = var0.read()) + 1;
               byte var75;
               byte var77;
               if (var40 == 0) {
                  var75 = 4;
                  var77 = 3;
               } else if (var40 == 1) {
                  var75 = 7;
                  var77 = 6;
               } else {
                  var75 = 10;
                  var77 = 9;
               }

               a(10, 0);
               g = new b(a[var75], true);
               h = new b(a[var77], true);
               h.g = 0;
               h.h = 0;
               e = new int[12];
               g.g = (var0.read() + var14) * B;
               g.h = (var0.read() + var16) * C;
               e[0] = (var0.read() + var14) * B;
               e[1] = (var0.read() + var16) * C;
               e[2] = (var0.read() + var14) * B;
               e[3] = (var0.read() + var16) * C;
               e[4] = (var0.read() + var14) * B;
               e[5] = (var0.read() + var16) * C;
               e[6] = (var0.read() + var14) * B;
               e[7] = (var0.read() + var16) * C;
               e[8] = (var0.read() + var14) * B;
               e[9] = (var0.read() + var16) * C;
               e[10] = (var0.read() + var14) * B;
               e[11] = (var0.read() + var16) * C;
               z = 1;
               y = 1;

               for (int var33 = 0; var33 < 6; var33++) {
                  int var78 = var33 * 2;
                  if (e[var78 + 0] != 0 && e[var78 + 1] != 0) {
                     z++;
                     y++;
                  }
               }

               int var50 = var0.read() + var14;
               int var60 = var0.read() + var16;
               int var66 = Math.abs(var0.read());
               f = new b(a[40], true);
               e = new b(a[148], false);
               a = 0;
               f.g = var50 * B;
               f.h = var60 * C;
               short[] var79 = f.a();
               int var28 = f.b();
               var28++;
               int var10002 = ++var28;
               var28++;
               u = f.g + var79[var10002];
               v = f.h + var79[var28];
               f.i = u;
               f.j = v + (C << 1);
               w = v;
               if (var66 > 0) {
                  w = w - v % C;
               }

               if (var66 > 1) {
                  w = w - C * (var66 - 1);
               }
               break;
            case 13:
               int var48 = (var0.read() + var14) * B;
               int var58 = (var0.read() + var16) * C;
               a.g = var0.readShort();
               a.h = var0.read();
               a.i = var0.readShort();
               a.j = var0.readShort();
               var48 += var0.read();
               var58 += var0.read();
               a.e = var48 << 16;
               a.f = var58 << 16;
               a.c = var0.readShort();
               break;
            case 14:
               int var32 = var0.read() + var14;
               int var39 = var0.read() + var16;
               short var47 = var0.readShort();
               short var57 = var0.readShort();
               short var65 = var0.readShort();
               a.k = var32 * B;
               a.l = (var39 + 1) * C;
               a.m = var47;
               a.n = var57;
               a.o = var65;
               break;
            case 15:
               int var46 = var0.read() + var14;
               int var56 = var0.read() + var16;
               int var64 = var0.read();
               var0.read();
               a.p = var46 * B + var64;
               a.q = var56 * C + (C >> 1);
               break;
            case 16:
               int var31 = var0.read() + var14;
               int var38 = var0.read() + var16;
               int var45 = var0.read();
               int var55 = var0.read();
               al = var31 * B;
               am = var38 * C;
               an = var45 * B;
               ao = var55 * C;
               break;
            case 17:
               var0.read();
               break;
            case 18:
               int var6 = var0.read();
               int var7 = var0.read();
               int var8 = var0.read();
               int var9 = var0.read();
               int var12 = var0.read();
               int var10 = var0.read();
               var0.read();
               int var24 = var0.read();
               int var25 = var0.read();
               int var26 = var0.read();
               int var27 = var0.read();
               a[var6] = new int[10];
               a[var6][0] = var7 * (B + 0);
               a[var6][1] = var8 * (C + 0);
               a[var6][2] = var10;
               a[var6][3] = var6;
               a[var6][4] = var9;
               a[var6][5] = var12;
               a[var6][6] = var24;
               a[var6][7] = var25;
               a[var6][8] = var26;
               a[var6][9] = var27;
               if (var8 % 2 == 1) {
                  a[var6][0] = a[var6][0] + 20;
               }

               if (aq < var6) {
                  aq = var6;
               }
               break;
            case 19:
               c[var4 * 3 + 1] = var0.read() * B;
               c[var4 * 3 + 2] = var0.read() * C;
               c[var4 * 3 + 0] = var0.read() + 1;
               var4++;
         }
      }

      if (DCTuxedo.e) {
         if (DCTuxedo.b.length >= 39) {
            DCTuxedo.b[39] = 5;
         }

         m();
         k();
      }

      var0.close();
      f.a(f.a);
      DCTuxedo.g = g != null;
   }

   private static int f(int var0) {
      if (var0 < 256) {
         if (a[var0] != null) {
            return a[var0][1];
         }
      } else {
         int var1 = (var0 - 256) * 3;
         if (c[var1 + 0] != 0) {
            return c[var1 + 2];
         }
      }

      return Integer.MAX_VALUE;
   }

   private static void k() {
      int var0 = A;
      var0 += 20;

      for (int var1 = 1; var1 < var0; var1++) {
         if (var1 < A) {
            d[var1] = var1;
         } else {
            int var2 = var1 - A;
            d[var1] = 256 + var2;
         }
      }

      boolean var3 = false;

      do {
         var3 = true;

         for (int var4 = 1; var4 < var0 - 1; var4++) {
            int var7 = f(d[var4]);
            int var8 = f(d[var4 + 1]);
            if (var7 > var8) {
               int var5 = d[var4];
               d[var4] = d[var4 + 1];
               d[var4 + 1] = var5;
               var3 = false;
            }
         }
      } while (!var3);
   }

   private static void l() {
      for (int var0 = 0; var0 < A; var0++) {
         if (a[var0] != null) {
            boolean var1 = false;

            for (int var2 = 6; var2 <= 9; var2++) {
               if (a[var0][var2] > 0 && DCTuxedo.b[a[var0][var2]] >= 2) {
                  var1 = true;
               }
            }

            if (var1 && a[var0][4] == 0) {
               DCTuxedo.b[var0] = 2;
            } else if (var1 && a[var0][4] > 0 && DCTuxedo.b[var0] == 0) {
               DCTuxedo.b[var0] = 1;
            }
         }
      }
   }

   private static void m() {
      l();
      l();
      boolean var0 = false;

      for (int var1 = 0; var1 < A; var1++) {
         if (a[var1] != null && a[var1][4] == 3 && DCTuxedo.b[var1] >= 2 && a[var1][5] == DCTuxedo.a - 1) {
            var0 = true;
            break;
         }
      }

      if (var0) {
         switch (DCTuxedo.a) {
            case 1:
               DCTuxedo.a = 2;
               b = true;
               return;
            case 2:
               DCTuxedo.a = 3;
               b = true;
               return;
            case 3:
               DCTuxedo.a = 4;
               b = true;
         }
      }
   }

   public static void a(int var0) {
      if (a == null) {
         a = new b[2];
      }

      if (a == null) {
         a = new int[4];
      }

      if (var0 == 0) {
         a[0] = new b(a[128], false);
         a[1] = new b(a[127], false);
         a[0] = 16752725;
         a[1] = 16776573;
         a[2] = 10086143;
         a[3] = 9272959;
      } else if (var0 == 1) {
         a[0] = new b(a[130], false);
         a[1] = new b(a[129], false);
         a[0] = 9161471;
         a[1] = 16707585;
         a[2] = 11132138;
         a[3] = 16580607;
      } else if (var0 == 2) {
         a[0] = new b(a[131], false);
         a[1] = null;
         a[0] = 5609137;
         a[1] = 8678737;
         a[2] = 8678737;
         a[3] = 12870685;
      } else {
         if (var0 == 3) {
            a[0] = new b(a[132], false);
            a[1] = new b(a[133], false);
            a[0] = 4572397;
            a[1] = 15914200;
            a[2] = 16777215;
            a[3] = 11983859;
         }
      }
   }

   public static void a(Graphics var0) {
      b(var0, false);
      if (a[DCTuxedo.g][5] == 2) {
         g(var0);
      } else if (DCTuxedo.i) {
         a(var0, true);
      }

      b(var0, 0, DCTuxedo.b, DCTuxedo.a, q, r);
      c(var0, 0, DCTuxedo.b, DCTuxedo.a, q, r);
   }

   private static void b(Graphics var0, boolean var1) {
      int var4 = 300;
      if (300 < DCTuxedo.a) {
         var4 = DCTuxedo.a;
      }

      int var6 = 300 - DCTuxedo.b;
      int var7 = var4 - DCTuxedo.a;
      int var2;
      int var3;
      if (var1) {
         var2 = -a[0].d();
         var3 = 0;
      } else {
         int var8 = DCTuxedo.b - F | 1;
         int var9 = DCTuxedo.a - G | 1;
         int var10 = 100 * q / var8;
         int var11 = 100 * r / var9;
         var2 = var6 * var10 / 100;
         var3 = var7 * var11 / 100;
      }

      int var17;
      int var18;
      if ((var18 = (var17 = var3 + 150) - 110) > 0) {
         var0.setColor(a[0]);
         var0.fillRect(0, 0, DCTuxedo.b, var18);
      }

      int var19;
      if ((var19 = var17 + 110) < DCTuxedo.a) {
         var0.setColor(a[3]);
         var0.fillRect(0, var19, DCTuxedo.b, DCTuxedo.a - var19);
      }

      l.a(var0, 0, var18, DCTuxedo.b, 110, a[0], a[1], 5);
      l.a(var0, 0, var17, DCTuxedo.b, 110, a[2], a[3], 5);
      int var12 = a[0].f();
      int var13 = a[0].d();
      int var14 = 150 - var12 + var2;

      while (var14 + var12 <= 0) {
         var14 += var12;
      }

      while (var14 - var13 < DCTuxedo.b) {
         a[0].a(var0, var14, var17);
         var14 += var12;
      }

      if (a[1] != null) {
         int var15 = (var12 = a[1].f()) * (DCTuxedo.f % 4000) / 4000;
         int var16 = 150 - var12 + var2 - var15;

         while (var16 < -var12) {
            var16 += var12;
         }

         while (var16 < DCTuxedo.b + 150) {
            a[1].a(var0, var16, var17);
            var16 += var12;
         }
      }
   }

   public static final void b() {
      if (a[DCTuxedo.g][5] == 2) {
         d = new b(a[20], true);
      } else {
         b = new b(a[18], false);
         c = new b(a[19], false);
      }
   }

   private static void g(Graphics var0) {
      if (DCTuxedo.c == 1002) {
         var0.setClip(0, 0, DCTuxedo.b, DCTuxedo.a);
         int var4 = q;
         int var5 = r;
         b var3 = d;
         int var6 = d.f();
         int var7 = var3.g();
         int var8 = DCTuxedo.e >> 6;
         int var9 = DCTuxedo.e >> 10;
         int var1 = -var6 + ((17 * c(var9 + var9) >> 10) - var4 + ((DCTuxedo.g & 2) == 0 ? -var8 : var8)) % var6;
         int var2 = -var7 + (-var8 - var5) % var7;
         int var10 = DCTuxedo.b;
         int var11 = DCTuxedo.a;
         int var12 = var1;

         do {
            int var13 = var2;

            do {
               var3.a(var0, var12, var13);
            } while ((var13 += var7) < var11);
         } while ((var12 += var6) < var10);
      }
   }

   public static final void a(Graphics var0, boolean var1) {
      var0.setClip(0, 0, DCTuxedo.b, DCTuxedo.a);
      int var5 = q;
      int var6 = r;
      int var2;
      int var3;
      b var4;
      int var7;
      int var8;
      if (var1) {
         var4 = b;
         var7 = b.f();
         var8 = var4.g();
         int var9;
         int var10 = (var9 = DCTuxedo.e >> 7) >> 6;
         var2 = -var7 + ((7 * c(var10 + var10) >> 10) - (var5 >> 2)) % var7;
         var3 = -var8 - (-var9 + (var6 >> 2)) % var8;
      } else {
         var4 = c;
         var7 = c.f();
         var8 = var4.g();
         int var13;
         int var15 = (var13 = DCTuxedo.e >> 6) >> 5;
         int var11 = (DCTuxedo.g & 2) == 0 ? -(DCTuxedo.e >> 6) : DCTuxedo.e >> 6;
         var2 = -var7 + ((15 * b(var15) >> 10) - (var5 >> 1) + var11) % var7;
         var3 = -var8 - (-var13 + (var6 >> 1)) % var8;
      }

      int var14 = DCTuxedo.b;
      int var16 = DCTuxedo.a;
      int var17 = var2;

      do {
         int var12 = var3;

         do {
            var4.a(var0, var17, var12);
         } while ((var12 += var8) < var16);
      } while ((var17 += var7) < var14);
   }

   private static int a(int var0, int var1, int var2) {
      for (int var3 = 0; var3 < 40; var3++) {
         if (b[var3] == null) {
            b[var3] = new b(a[f[var2]], true);
            b[var3].e = var2;
            b[var3].g = (var0 << 16) * B;
            b[var3].h = (var1 << 16) * C;
            b[var3].i = var0;
            b[var3].j = var1 + 1;
            if (var2 == 4 || var2 == 5 || var2 == 6 | var2 == 7 || var2 == 8 || var2 == 9) {
               b[var3].d = a(2500);
            }

            a(var2, 0);
            return var3;
         }
      }

      return -1;
   }

   private static void h(int var0) {
      int var1 = b[var0].e;
      switch (b[var0].e) {
         case 4:
         case 5:
         case 6:
         case 7:
         case 8:
         case 9:
         case 11:
         case 12:
         case 13:
            int var2 = (b[var0].g >> 16) + (B >> 1);
            int var3 = (b[var0].h >> 16) + (C >> 1);
            if (var1 == 8) {
               c(var2, var3, 17);
            } else if (var1 == 6) {
               c(var2, var3, 18);
            } else {
               c(var2, var3, 5);
            }

            c(var2, var3, 1);
            t();
            g++;
            if (g > 1) {
               int var4 = 0;
               var4 = 8 | g << 8;
               c(var2, var3, var4);
            }
         case 10:
         default:
            break;
         case 14:
            if (a(2) == 0) {
               c((b[var0].g >> 16) + (B >> 1), (b[var0].h >> 16) + (C >> 1), 1);
            } else {
               c((b[var0].g >> 16) + (B >> 1), (b[var0].h >> 16) + (C >> 1), 16);
            }

            t();
      }

      a(var1, 1);
      b[var0] = null;
   }

   public static final void b(Graphics var0) {
      for (int var1 = 0; var1 < 40; var1++) {
         if (b[var1] != null) {
            int var2 = b[var1].e;
            int var3 = (b[var1].g >> 16) - q;
            int var4 = (b[var1].h >> 16) - r;
            switch (var2) {
               case 0:
               case 2:
                  break;
               default:
                  int var5 = var3 - b[var1].f();
                  int var6 = var4 - b[var1].g();
                  if (a(var5, var6, b[var1].f() << 1, b[var1].g() << 1, 0, 0, DCTuxedo.b, DCTuxedo.a)) {
                     b[var1].a(var0, var3, var4);
                  }
            }
         }
      }

      if (DCTuxedo.g) {
         e(var0);
         f(var0);
      }
   }

   public static final void b(int var0) {
      int var1 = c;
      int var2 = d;
      int var3 = (a.g >> 16) - (var1 >> 1);
      int var4 = (a.h >> 16) - (var2 >> 1);

      for (int var5 = 0; var5 < 40; var5++) {
         if (b[var5] != null) {
            int var6 = b[var5].e;
            int var7 = b[var5].g >> 16;
            int var8 = b[var5].h >> 16;
            if (var6 != 0) {
               if (var6 != 2 && var6 != 3 && var6 != 15 && b(b[var5].i, b[var5].j) == a.a) {
                  h(var5);
               } else {
                  switch (var6) {
                     case 3:
                     case 4:
                     case 5:
                     case 6:
                     case 7:
                     case 8:
                     case 9:
                     case 11:
                     case 12:
                     case 13:
                        b[var5].a(var0);
                        short[] var9 = b[var5].a();
                        int var39 = b[var5].b();
                        var39 += 2;
                        var7 += var9[var39++];
                        var8 += var9[var39++];
                        short var44;
                        int var45 = (var44 = var9[var39]) << 1;
                        int var46 = c >> 1;
                        int var47 = d >> 1;
                        int var15 = var46 < var47 ? var46 : var47;
                        int var16 = var3 + var46;
                        int var17 = var4 + var47;
                        int var18 = var15 + var44;
                        int var19 = var16 - var7;
                        int var20 = var17 - var8;
                        int var21 = a;
                        int var22 = b;
                        int var23 = var16 - var15;
                        int var24 = var17 - var15;
                        int var25 = var15 << 1;
                        int var26 = var15 << 1;
                        if (a(var23, var24, var25, var26, var7 - var44, var8 - var44, var45, var45) && var19 * var19 + var20 * var20 < var18 * var18) {
                           int var27 = (a >> 16) + var46 - var7;
                           int var28 = (b >> 16) + var47 - var8;
                           int var29 = d(var27 * var27 + var28 * var28) | 1;
                           int var30 = (var27 << 8) / var29;
                           int var31 = (var28 << 8) / var29;
                           int var32 = e;
                           int var33 = f;
                           int var34 = (e * var30 >> 8) + (f * var31 >> 8);
                           short var35 = a[6];
                           e = (-2 * (var34 * var30 >> 8) + var32) / 100 * var35;
                           f = (-2 * (var34 * var31 >> 8) + var33) / 100 * var35;
                           a.g = var21;
                           a.h = var22;
                           if (var6 == 4 || var6 == 5 || var6 == 6 || var6 == 7 || var6 == 8 || var6 == 9 || var6 == 11 || var6 == 12 || var6 == 13) {
                              h(var5);
                           }

                           if (i == 1) {
                              i = 2;
                              c(a.g >> 16, a.h >> 16, 2);
                           }

                           if (l == 1) {
                              l = 0;
                           }

                           k++;
                           if (var6 == 3) {
                              c(a.g >> 16, a.h >> 16, 1);
                           }

                           if (g.a(DCTuxedo.l, 1)) {
                              g.h = 900;
                           }

                           a.a(3 + a(3), -1, false);
                        }
                     case 10:
                     case 14:
                     default:
                        break;
                     case 15:
                        if (b[var5].b == 0 && a(var3, var4, var1, var2, var7, var8, b[var5])) {
                           int var10 = b[var5].i >> 16;
                           int var11 = b[var5].j >> 16;
                           int var12 = var10 + (b[var5].i & 0xFF);
                           int var13 = var11 + (b[var5].j & 0xFF);

                           for (int var38 = b[var5].i >> 16; var38 < var12; var38++) {
                              for (int var43 = b[var5].j >> 16; var43 < var13; var43++) {
                                 int var14;
                                 if ((var14 = b(var38, var43)) == a.d) {
                                    a(var38, var43, a.a);
                                    if ((var38 & 1) == (var43 & 1)) {
                                       c(var38 * B, var43 * C, 3);
                                    }
                                 } else if (var14 == a.a) {
                                    a(var38, var43, a.d);
                                    if ((var38 & 1) == (var43 & 1)) {
                                       c(var38 * B, var43 * C, 3);
                                    }
                                 }
                              }
                           }

                           b[var5].b(1);
                        }
                  }
               }
            }
         }
      }

      if (DCTuxedo.g) {
         f(var0);
         g(var0);
      }
   }

   public static final void a(int var0, int var1) {
      b[var0 * 2 + var1]++;
      if (var1 == 0) {
         O = O + a.a[var0];
      } else {
         if (var1 == 1) {
            M = M + a.a[var0];
         }
      }
   }

   public static final void c() {
      I = 0;
      J = 0;
      K = 0;
      L = 0;
      M = 0;
      O = 0;
      if (b != null) {
         for (int var0 = 0; var0 < 32; var0++) {
            b[var0] = 0;
         }
      }
   }

   public static final int a() {
      return b[8] + b[10] + b[12] + b[14] + b[16] + b[18] + b[20] + b[22] + b[24] + b[26];
   }

   public static final int b() {
      return b[9] + b[11] + b[13] + b[15] + b[17] + b[19] + b[21] + b[23] + b[25] + b[27];
   }

   public static final int c() {
      return b[28];
   }

   public static final int d() {
      return b[29];
   }

   private static boolean a(int var0, int var1) {
      if (var0 >= 0 && var0 <= D * B - 1 && var1 >= 0 && var1 <= E * C - 1) {
         int var2 = var0 / B;
         int var3 = var1 / C;
         int var4 = b(var2, var3);
         return a.a != var4 && a.b != var4;
      } else {
         return true;
      }
   }

   public static int a(int var0, int var1, int var2, int var3, int var4, int var5, int var6) {
      int var7 = var0 >> 16;
      int var8 = var1 >> 16;
      int var9 = (var0 + var4 >> 16) - var7;
      int var10 = (var1 + var5 >> 16) - var8;
      U = 0;
      V = 0;
      W = var4;
      X = var5;
      int var11 = 0;
      int var12 = 0;
      int var13 = 0;
      int var14;
      if ((var14 = Math.max(Math.abs(var9), Math.abs(var10))) == 0) {
         var14 = 1;
      }

      for (int var15 = 1; var15 <= var14; var15++) {
         var12 = var9 * var15 / var14;
         var13 = var10 * var15 / var14;
         if ((var11 = a(var7 + var12, var8 + var13, var2, var3, var6)) != 0) {
            W = var9 * (var15 - 1) / var14 << 16;
            X = var10 * (var15 - 1) / var14 << 16;
            if (var11 != 2 || var11 == 2 && !b(var7 + (var2 >> 1), var8 + (var3 >> 1))) {
               if (var11 == 2) {
                  U = a[7];
                  V = a[8];
               }

               if (var11 != 2) {
                  if (var4 > 0) {
                     if (a(var7 + var2 + var12, var8) || a(var7 + var2 + var12, var8 + var3)) {
                        S = -256;
                     }
                  } else if (var4 < 0 && (a(var7 + var12, var8) || a(var7 + var12, var8 + var3))) {
                     S = 256;
                  }

                  if (var5 > 0) {
                     if (a(var7, var8 + var3 + var13) || a(var7 + var2, var8 + var3 + var13)) {
                        T = -256;
                     }
                  } else if (var5 < 0 && (a(var7, var8 + var13) || a(var7 + var2, var8 + var13))) {
                     T = 256;
                  }
               }

               if (S == 0 && T == 0) {
                  if (var5 > 0) {
                     T = -256;
                  } else if (var5 < 0) {
                     T = 256;
                  } else if (var4 > 0) {
                     S = -256;
                  } else {
                     S = 256;
                  }
               }
            }

            if (var6 == 1 && var11 != 3 && g.a(DCTuxedo.l, 8)) {
               g(P / B, Q / C);
            }
            break;
         }
      }

      return var11;
   }

   private static int a(int var0, int var1, int var2, int var3, int var4) {
      if (DCTuxedo.c == 1002) {
         if (var0 < 0 || var0 + var2 > D * B - 1 || var1 + var3 > E * C - 1) {
            U = 125;
            V = 125;
            return 3;
         }

         if (var1 < 0) {
            return 0;
         }
      } else if (var0 < 0 || var0 + var2 > D * B - 1 || var1 < 0 || var1 + var3 > E * C - 1) {
         U = 125;
         V = 125;
         return 3;
      }

      int var5 = 0;
      if ((var5 = b(var0, var1 + var3, var4)) != 0) {
         return var5;
      } else if ((var5 = b(var0 + var2, var1 + var3, var4)) != 0) {
         return var5;
      } else if ((var5 = b(var0, var1, var4)) != 0) {
         return var5;
      } else {
         return (var5 = b(var0 + var2, var1, var4)) != 0 ? var5 : 0;
      }
   }

   private static int b(int var0, int var1, int var2) {
      int var3 = var0 / B;
      int var4 = var1 / C;
      int var5 = 1;
      int var6 = b(var3, var4);
      if (a.a == var6 || a.b == var6) {
         var5 = 0;
      }

      if (a(var6)) {
         var5 = a(var0 - var3 * B, var1 - var4 * C, var6) ? 2 : 0;
      }

      if (var5 != 0) {
         switch (var2) {
            case 1:
               boolean var9 = var5 != 0;

               for (int var10 = 0; var10 < a.a.length; var10++) {
                  if (var6 == a.a[var10][0]) {
                     if (l != 0) {
                        L++;
                        a(var3, var4, a.a);
                        g.d = true;
                        c(a.g >> 16, a.h >> 16, 12);
                        var9 = false;
                        var5 = 0;
                     } else {
                        a(var3, var4, a.a[var10][1]);
                        if (a.a[var10][1] == a.a) {
                           L++;
                        }

                        g.d = true;
                        c(a.g >> 16, a.h >> 16, 12);
                        if (a.a[var10][2] == 0) {
                           var9 = false;
                           var5 = 0;
                        }
                     }

                     if (var6 == a.c) {
                        f(var3, var4);
                     }
                     break;
                  }
               }

               if (var9) {
                  i(var6);
               }
               break;
            case 2:
               boolean var7 = var5 != 0;

               for (int var8 = 0; var8 < a.a.length; var8++) {
                  if (var6 == a.a[var8][0]) {
                     a(var3, var4, a.a[var8][1]);
                     if (a.a[var8][2] == 0) {
                        var7 = false;
                        var5 = 0;
                     }

                     if (var6 == a.e || var6 == a.f) {
                        if ((a(2) & 1) == 0) {
                           c(var0 + (B >> 1), var1 + (C >> 1), 1);
                        } else {
                           c(var0 + (B >> 1), var1 + (C >> 1), 16);
                        }

                        t();
                        a(14, 1);
                     }

                     if (var6 == a.c) {
                        f(var3, var4);
                     }
                     break;
                  }
               }

               if (var7) {
                  i(var6);
               }
         }

         R = var6;
         P = var0;
         Q = var1;
      }

      return var5;
   }

   private static void f(int var0, int var1) {
      int var2 = var0 * B;
      int var3 = var1 * C;
      c(var2, var3, 3);
      c(var2 - 20, var3 + 20, 3);
      c(var2 - 20, var3 - 20, 3);
      c(var2 + 20, var3 - 20, 3);
      c(var2 + 20, var3 + 20, 3);

      for (int var4 = 0; var4 < 3; var4++) {
         h(var0 - 1 + var4, var1 - 4);
         h(var0 - 1 + var4, var1 + 4);
      }

      int var5 = 0;

      for (int var6 = 0; var6 < 5; var6++) {
         h(var0 - 2 + var6, var1 - 3);
         h(var0 - 2 + var6, var1 + 3);
         if (var5 == 2) {
            h(var0 - 2 + var6, var1 - 3);
            h(var0 - 2 + var6, var1 + 3);
         }

         var5++;
      }

      var5 = 0;

      for (int var7 = 0; var7 < 7; var7++) {
         h(var0 - 3 + var7, var1 - 2);
         h(var0 - 3 + var7, var1 - 1);
         h(var0 - 3 + var7, var1);
         h(var0 - 3 + var7, var1 + 1);
         h(var0 - 3 + var7, var1 + 2);
         if (var5 > 1 && var5 < 5) {
            h(var0 - 3 + var7, var1 - 2);
            h(var0 - 3 + var7, var1 + 2);
         }

         if (var5 > 0 && var5 < 6) {
            h(var0 - 3 + var7, var1 - 1);
            h(var0 - 3 + var7, var1);
            h(var0 - 3 + var7, var1 + 1);
         }

         var5++;
      }
   }

   private static void g(int var0, int var1) {
      h(var0, var1);
      h(var0, var1 - 1);
      h(var0, var1 + 1);
      h(var0 - 1, var1);
      h(var0 + 1, var1);
   }

   private static void h(int var0, int var1) {
      if (var0 >= 0) {
         if (var1 >= 0) {
            if (var0 <= D - 1) {
               if (var1 <= E - 1) {
                  int var2 = b(var0, var1);

                  for (int var3 = 0; var3 < a.a.length; var3++) {
                     if (var2 == a.a[var3][0]) {
                        if (DCTuxedo.d && (var2 == a.e || var2 == a.f)) {
                           if ((a(2) & 1) == 0) {
                              c(var0 * B + (B >> 1), var1 * C + (C >> 1), 1);
                           } else {
                              c(var0 * B + (B >> 1), var1 * C + (C >> 1), 16);
                           }

                           t();
                           a(14, 1);
                        }

                        byte var4 = a.a[var3][1];
                        a(var0, var1, var4);
                        if (var4 == a.a) {
                           L++;
                        }

                        if (var2 == a.c) {
                           f(var0, var1);
                           return;
                        }
                        break;
                     }
                  }
               }
            }
         }
      }
   }

   private static void i(int var0) {
      boolean var1 = true;
      int var2 = a.b.length / 3;

      for (int var3 = 0; var3 < var2; var3++) {
         int var4 = var3 * 3;
         if (a.b[var4 + 0] == var0) {
            U = a[a.b[var4 + 1]];
            V = a[a.b[var4 + 2]];
            var1 = false;
            break;
         }
      }

      if (var1) {
         U = a[7];
         V = a[8];
      }
   }

   private static boolean a(int var0) {
      for (int var1 = 0; var1 < a.a.length; var1++) {
         if (a.a[var1] == var0) {
            return true;
         }
      }

      return false;
   }

   private static boolean a(int var0, int var1, int var2) {
      int var3 = B;
      int var4 = C;
      int var5 = 10000;

      for (int var6 = 0; var6 < a.a.length; var6++) {
         if (a.a[var6] == var2) {
            var5 = var6;
         }
      }

      if (var5 < 5) {
         return b(var0, var1, -2, -1, var3, -1, var3, var4);
      } else if (var5 < 10) {
         return b(var0, var1, var3, -1, var3, var4, -2, var4);
      } else if (var5 < 15) {
         return b(var0, var1, -1, -1, var3 + 1, var4, -1, var4);
      } else {
         return var5 < 20 ? b(var0, var1, -1, -1, var3 + 1, -1, -1, var4) : false;
      }
   }

   private static boolean b(int var0, int var1) {
      int var2 = B;
      int var3 = C;
      int var4 = P / var2;
      int var5 = Q / var3;
      int var6 = R;
      int var7 = 0;

      for (int var8 = 0; var8 < a.a.length; var8++) {
         if (a.a[var8] == var6) {
            var7 = var8;
         }
      }

      int var10 = var0 - var4 * var2;
      int var9 = var1 - var5 * var3;
      if (var7 < 5) {
         if (c(0, var3, var10, var9, 5, 0, var2, var3 - 5)) {
            S = -160;
            T = 200;
            return true;
         }
      } else if (var7 < 10) {
         if (c(0, 0, var10, var9, var2, 5, 5, var3)) {
            S = -160;
            T = -200;
            return true;
         }
      } else if (var7 < 15) {
         if (c(var2, 0, var10, var9, -5, 5, var2 - 5, var3 + 5)) {
            S = 160;
            T = -200;
            return true;
         }
      } else if (var7 < 20 && c(var2, var3, var10, var9, var2 - 5, 0, 0, var3 - 5)) {
         S = 160;
         T = 200;
         return true;
      }

      return false;
   }

   public static boolean a(int var0, int var1, int var2, int var3, int var4, int var5, b var6) {
      short[] var7 = var6.a();
      int var8 = var6.a();
      short var9 = var7[var8++];

      for (int var10 = 0; var10 < var9; var10++) {
         int var10002 = ++var8;
         var8++;
         int var11 = var4 + var7[var10002];
         int var12 = var5 + var7[var8++];
         short var13 = var7[var8++];
         short var14 = var7[var8++];
         if (a(var0, var1, var2, var3, var11, var12, var13, var14)) {
            return true;
         }
      }

      return false;
   }

   private static final boolean b(int var0, int var1, int var2, int var3, int var4, int var5, int var6, int var7) {
      int var8 = (var1 - var3) * (var4 - var2) - (var0 - var2) * (var5 - var3);
      int var9 = (var1 - var5) * (var6 - var4) - (var0 - var4) * (var7 - var5);
      int var10 = (var1 - var7) * (var2 - var6) - (var0 - var6) * (var3 - var7);
      return var8 * var9 > 0 & var9 * var10 > 0;
   }

   private static boolean c(int var0, int var1, int var2, int var3, int var4, int var5, int var6, int var7) {
      int var8 = var6 - var4;
      int var9 = var7 - var5;
      int var10 = var0 - var4;
      int var11 = var1 - var5;
      int var12 = var8 * var11;
      int var13 = var9 * var10;
      int var14 = var2 - var4;
      int var15 = var3 - var5;
      int var16 = var8 * var15;
      int var17 = var9 * var14;
      return var12 * var16 + var13 * var17 >= 0;
   }

   public static final boolean a(int var0, int var1, int var2, int var3, int var4, int var5, int var6, int var7) {
      return var1 + var3 > var5 && var1 < var5 + var7 && var0 + var2 > var4 && var0 < var4 + var6;
   }

   public static final void d() {
      Y = 0;
      ak = 0;
      aj = 0;
   }

   public static final void a(int var0, int var1, int var2) {
      Y = 1;
      af = q;
      ag = r;
      ah = var0;
      ai = var1;
      aj = var2;
      ak = 0;
   }

   public static final void b(int var0, int var1, int var2) {
      switch (Y) {
         case 0:
            q = var1;
            r = var2;
            break;
         case 1:
            ak = Math.min(ak + var0, aj);
            if (ak == aj) {
               q = ah;
               r = ai;
               Y = 0;
            } else {
               q = af + (ah - af) * ak / aj;
               r = ag + (ai - ag) * ak / aj;
            }
            break;
         case 3:
            if (a.a) {
               if (ak == 0) {
                  af = q;
                  ag = r;
                  ak = 1;
               }

               ah = var1;
               ai = var2;
               ak = Math.min(ak + var0, 512);
               if (ak == 512) {
                  q = var1;
                  r = var2;
               } else {
                  q = af + ((ah - af) * ak >> 9);
                  r = ag + ((ai - ag) * ak >> 9);
               }
               break;
            } else {
               ak = 0;
            }
         case 2:
            if (an < DCTuxedo.b) {
               q = al + (an >> 1) - (DCTuxedo.b >> 1);
            } else {
               q = var1;
               if (q < al) {
                  q = al;
               }

               if (q > al + an - DCTuxedo.b) {
                  q = al + an - DCTuxedo.b;
               }
            }

            if (ao < DCTuxedo.a) {
               r = am + (ao >> 1) - (DCTuxedo.a >> 1);
            } else {
               r = var2;
               if (r < am) {
                  r = am;
               }

               if (r > am + ao - DCTuxedo.a) {
                  r = am + ao - DCTuxedo.a;
               }
            }
      }

      if (q < 0) {
         q = 0;
      }

      if (DCTuxedo.c == 1004) {
         if (r < C) {
            r = C;
         }
      } else if (r < 0) {
         r = 0;
      }

      int var3 = F - DCTuxedo.b;
      if (q > var3) {
         q = var3;
      }

      int var4 = G - DCTuxedo.a;
      if (r > var4) {
         r = var4;
      }
   }

   public static final void e() {
      for (int var0 = 0; var0 < 50; var0++) {
         d[var0] = null;
      }

      ap = 0;
   }

   public static final void c(int var0) {
      for (int var1 = 0; var1 < 50; var1++) {
         if (d[var1] != null) {
            int var2 = d[var1].e;
            switch (d[var1].e) {
               case 2:
               case 5:
               case 6:
                  d[var1].g = d[var1].g + d[var1].i * var0;
                  d[var1].h = d[var1].h + d[var1].j * var0;
                  d[var1].j += 25 * var0;
               case 3:
               case 4:
               case 7:
               case 9:
               case 10:
               case 12:
               case 13:
               case 14:
               case 15:
               case 16:
               default:
                  break;
               case 8:
                  d[var1].h = d[var1].h + d[var1].j * var0;
                  d[var1].j += 20 * var0;
                  if (d[var1].j > 0) {
                     d[var1].j = 0;
                  }
                  break;
               case 11:
               case 19:
                  d[var1].g = d[var1].g + d[var1].i * var0;
                  d[var1].h = d[var1].h + d[var1].j * var0;
                  break;
               case 17:
               case 18:
               case 20:
               case 21:
               case 22:
                  d[var1].g = d[var1].g + d[var1].i * var0;
                  d[var1].h = d[var1].h + d[var1].j * var0;
                  d[var1].j += 15 * var0;
            }

            d[var1].a(var0);
            d[var1].f -= var0;
            if (d[var1].f <= 0) {
               d[var1] = null;
               ap = var1;
            }
         }
      }
   }

   public static final void c(Graphics var0) {
      for (int var1 = 0; var1 < 50; var1++) {
         if (d[var1] != null) {
            int var2 = d[var1].e;
            int var3 = (d[var1].g >> 16) - q;
            int var4 = (d[var1].h >> 16) - r;
            switch (var2) {
               case 8:
                  a(var0, var3, var4, d[var1].f, d[var1].i);
                  break;
               case 11:
               case 19:
                  d[var1].a(var0, var3, var4);
                  break;
               default:
                  d[var1].a(var0, var3, var4);
            }
         }
      }
   }

   public static final void c(int var0, int var1, int var2) {
      int var3 = 0;
      var3 = var2 >> 8;
      var2 &= 255;
      int var4 = 0;
      if (ap < 49 && d[ap] == null) {
         var4 = ap;
      }

      boolean var5 = false;
      if (var2 == 20 || var2 == 21 || var2 == 22 || var2 == 5 || var2 == 17 || var2 == 18 || var2 == 6 || var2 == 8) {
         var5 = true;
      }

      while (var4 < 50) {
         if (d[var4] == null || var5 && d[var4].e == 11) {
            if (d[var4] != null) {
               d[var4] = null;
            }

            d[var4] = new b(a[b[var2][0]], b[var2][2] == 1);
            d[var4].g = var0 << 16;
            d[var4].h = var1 << 16;
            d[var4].i = 0;
            d[var4].j = 0;
            d[var4].e = var2;
            d[var4].f = b[var2][1];
            switch (var2) {
               case 2:
               case 5:
               case 6:
                  d[var4].i = a(5000) - 2500;
                  d[var4].j = -7250;
                  return;
               case 8:
                  d[var4].i = var3;
                  d[var4].j = -10000;
                  return;
               case 11:
               case 19:
                  d[var4].i = (var3 & 0xFF) - 128 << 5;
                  d[var4].j = (var3 >> 8) - 128 << 5;
                  return;
               case 17:
               case 18:
                  d[var4].i = a(5000) - 2500;
                  d[var4].j = -1250;
               case 3:
               case 4:
               case 7:
               case 9:
               case 10:
               case 12:
               case 13:
               case 14:
               case 15:
               case 16:
               default:
                  return;
            }
         }

         var4++;
      }
   }

   public static final void b(int var0, int var1) {
      for (byte var2 = 0; var2 < 255; var2 += 64) {
         int var4 = 128 + (b(var2) >> 3);
         int var5 = 128 + (c(var2) >> 3);
         int var6 = var4 | var5 << 8;
         int var3 = 19 | var6 << 8;
         c(var0, var1, var3);
      }
   }

   private static void i(int var0, int var1) {
      for (int var2 = 0; var2 < 26; var2++) {
         int var4 = a(255);
         int var5 = 50 + a(78);
         int var6 = 128 + (var5 * b(var4) >> 10);
         int var7 = 128 + (var5 * c(var4) >> 10);
         int var8 = var6 | var7 << 8;
         int var3 = 11 | var8 << 8;
         c(var0, var1, var3);
      }
   }

   public static final void c(int var0, int var1) {
      int var2 = S;
      int var3 = T;
      int var4 = a(var2, var3) | 1;
      var2 = (var2 << 8) / var4;
      int var14;
      int var5 = -(var14 = (var3 << 8) / var4);
      int var6 = var2;

      for (int var7 = 0; var7 < 8; var7++) {
         if (var7 == 4) {
            var5 = var14;
            var6 = -var2;
         }

         int var9 = var2 * a(8) >> 8;
         int var10 = var14 * a(8) >> 8;
         int var11 = 128 + (var5 * (64 + a(64)) >> 8);
         int var12 = 128 + (var6 * (64 + a(64)) >> 8);
         var11 |= var12 << 8;
         int var8 = 11 | var11 << 8;
         c(var0 + var9, var1 + var10, var8);
      }

      c(var0, var1, 10);
   }

   public static void a(Graphics var0, int var1, int var2, int var3, int var4, int var5) {
      var0.setColor(5232383);
      var0.fillRect(0, 0, DCTuxedo.b, DCTuxedo.a);
      int var6 = 0;
      int var7 = 0;
      int var8 = var4 / B;
      int var9 = var5 / C - 1;
      int var10 = var8 + var2 / B + 2;
      int var11 = var9 + var3 / C + 4;
      int var12 = var8 * B - var4;
      int var13 = var9 * C - var5;
      int var14 = -var12;
      if (var9 % 2 == 0) {
         var6 = 1;
      }

      for (int var15 = var9; var15 < var11; var15++) {
         var7 = var15 * D + var8;

         for (int var16 = var8; var16 < var10; var16++) {
            if (var6 == 1) {
               a(var0, var12 + 20 - 8 - var14, var13 - 10, var7);
            } else {
               a(var0, var12 - 8 - var14, var13 - 10, var7);
            }

            var12 += 40;
            var7++;
         }

         var13 += 5;
         var12 = var1;
         var6 = ~var6 & 1;
      }

      var0.setClip(0, 0, f.e(), f.a());
   }

   private static void a(Graphics var0, int var1, int var2, int var3) {
      if (var3 >= 0 && var3 < a.length) {
         byte var6;
         if ((var6 = a[var3]) != 22) {
            int var7 = f.getWidth() / 28;
            int var8 = var6 % var7 * 28;
            int var9 = var6 / var7 * 15;
            var0.setClip(var1, var2, 28, 15);
            var0.drawImage(f, var1 - var8, var2 - var9, 20);
         }
      }
   }

   private static void b(Graphics var0, int var1, int var2, int var3, int var4, int var5) {
      int var7 = var4 / B;
      int var8 = var5 / C;
      int var9 = var7 + var2 / B + 2;
      int var10 = var8 + var3 / C + 2;
      int var11 = var7 * B - var4;
      int var12 = var8 * C - var5;
      int var13 = -var11;
      var11 = var1;
      int var14 = a.getWidth() / B;

      for (int var15 = var8; var15 < var10; var15++) {
         int var6 = var15 * D + var7;

         for (int var16 = var7; var16 < var9; var16++) {
            if (var6 >= 0 && var6 < a.length) {
               int var17 = a[var6];
               boolean var18 = false;
               if (DCTuxedo.f) {
                  var18 = true;
               } else if (var17 > 11) {
                  var18 = true;
                  var17 = var17 - 11 - 1;
               }

               if (var18) {
                  int var19 = var17 % var14 * B;
                  int var20 = var17 / var14 * C;
                  var0.setClip(var11 - var13, var12, B, C);
                  var0.drawImage(a, var11 - var19 - var13, var12 - var20, 20);
               }
            }

            var11 += B;
            var6++;
         }

         var12 += C;
         var11 = var1;
      }

      var0.setClip(0, 0, f.e(), f.a());
   }

   private static void c(Graphics var0, int var1, int var2, int var3, int var4, int var5) {
      int var7 = var4 / 20;
      int var8 = var5 / C;
      int var9 = var7 + var2 / 20 + 2;
      int var10 = var8 + var3 / C + 2;
      int var11 = var7 * 20 - var4;
      int var12 = (var10 - 1) * C - var5;
      int var13 = -var11;
      var11 = var1;
      int var14 = e.getWidth() / 20;

      for (int var15 = var10 - 1; var15 >= var8; var15--) {
         int var6 = var15 * D + var7;

         for (int var16 = var7; var16 < var9; var16++) {
            byte var17;
            if (var6 >= 0 && var6 < a.length && (var17 = a[var6]) <= 11) {
               int var18 = var17 % var14 * 20;
               int var19 = var17 / var14 * 20;
               var0.setClip(var11 - var13, var12, 20, 20);
               var0.drawImage(e, var11 - var18 - var13, var12 - var19, 20);
            }

            var11 += B;
            var6++;
         }

         var12 -= C;
         var11 = var1;
      }

      var0.setClip(0, 0, f.e(), f.a());
   }

   public static int b(int var0, int var1) {
      return a[var1 * D + var0] & 0xFF;
   }

   private static void a(int var0, int var1, byte var2) {
      a[var1 * D + var0] = var2;
   }

   public static void a(b var0) {
      i = var0;
   }

   public static void a(Graphics var0, l var1, int var2) {
      a(var0, var1, var2, true, true);
   }

   public static void a(Graphics var0, l var1, int var2, boolean var3, boolean var4) {
      b(var0, var1, var2, var4, true);
   }

   public static void b(Graphics var0, l var1, int var2, boolean var3, boolean var4) {
      var0.setClip(0, 0, DCTuxedo.b, DCTuxedo.a);
      int var5 = var1.d;
      int var6 = var1.e;
      int var7;
      int var8;
      if (var2 > 512) {
         var7 = var1.f;
         var8 = var1.g;
      } else {
         var7 = var1.f * var2 / 512;
         var8 = var1.g * var2 / 512;
         var5 = (DCTuxedo.b >> 1) - (var7 >> 1);
         var6 = (DCTuxedo.a >> 1) - (var8 >> 1);
      }

      i.b(0);
      short var9 = i.a()[i.a() + 4];
      i.b(1);
      short var10 = i.a()[i.a() + 4];
      i.b(2);
      short var11 = i.a()[i.a() + 5];
      if (var4) {
         if (var8 - (var10 << 1) > 1) {
            l.a(var0, var5 + var10, var6 + var10, var7 - (var10 << 1), var8 - (var10 << 1), 13757951, 15724527, 5);
         }
      } else {
         var0.setColor(13757951);
         var0.fillRect(var5 + var10, var6 + var10, var7 - (var10 << 1), var8 - (var10 << 1));
      }

      var0.setClip(var5 + var10, var6, var7 - (var10 << 1), var8);

      for (int var12 = var5; var12 < var5 + var7; var12 += var9) {
         i.b(0);
         i.a(var0, var12, var6);
         i.b(4);
         i.a(var0, var12, var6 + var8);
      }

      var0.setClip(var5, var6 + var10, var7, var8 - (var10 << 1));

      for (int var13 = var6; var13 < var6 + var8; var13 += var11) {
         i.b(6);
         i.a(var0, var5, var13);
         i.b(2);
         i.a(var0, var5 + var7, var13);
      }

      var0.setClip(0, 0, DCTuxedo.b, DCTuxedo.a);
      i.b(7);
      i.a(var0, var5, var6);
      i.b(1);
      i.a(var0, var5 + var7, var6);
      i.b(3);
      i.a(var0, var5 + var7, var6 + var8);
      i.b(5);
      i.a(var0, var5, var6 + var8);
      if (var3 && var2 > 512) {
         var1.a(var0);
      }
   }

   private static boolean a() {
      return at % 2 == 0;
   }

   private static void n() {
      b = new l();
      b.b = 9688060;
      b.a(0, 4, 2);
      b.a(f.a(110), null, 1);
      b.b(DCTuxedo.a[0], null, null);
      b.a(0, 0, f.a(111), null, 0);
      b.a(1, 0, f.a(112), null, 1);
      b.a(2, 0, f.a(113), null, 2);
      b.a(3, 0, f.a(114), null, 3);
      DCTuxedo.a(b, 5, DCTuxedo.a >> 2, DCTuxedo.b - 10, DCTuxedo.a >> 1);
      b.a(0, 0);
      b.a(5, 1);
      b.c = 0;
      b.c(0);
      b.a(2);
   }

   public static final void d(int var0) {
      if (var0 == 0) {
         if (f == null) {
            f = b.a(131270, 0, 1);
            return;
         }
      } else {
         if (var0 == 1) {
            e = new b[29];
            e[5] = new b(a[111], true);
            e[7] = new b(a[113], true);
            e[0] = new b(a[99], true);
            e[1] = new b(a[100], true);
            e[2] = new b(a[101], true);
            e[3] = new b(a[102], true);
            e[13] = new b(a[112], false);
            e[15] = new b(a[114], false);
            return;
         }

         if (var0 == 2) {
            e[19] = new b(a[98], false);
            e[20] = new b(a[142], true);
            e[21] = new b(a[143], false);
            e[22] = new b(a[145], false);
            e[23] = new b(a[144], false);
            e[26] = new b(a[147], true);
            e[27] = new b(a[146], true);
            return;
         }

         if (var0 == 3) {
            c = new b[8];
            c[0] = new b(a[103], false);
            c[1] = new b(a[105], false);
            c[2] = new b(a[106], false);
            c[3] = new b(a[104], false);
            c[4] = new b(a[107], false);
            c[5] = new b(a[109], false);
            c[6] = new b(a[110], false);
            c[7] = new b(a[108], false);
            o();
            return;
         }

         if (var0 == 4) {
            aa = 13;
            DCTuxedo.d = 0;
            n();
            return;
         }

         if (var0 == 5) {
            a(1);
            h();
            return;
         }

         if (var0 == 6) {
            if (!DCTuxedo.a[21]) {
               f = f.a(122);
            }

            if (!DCTuxedo.a[22]) {
               g = f.a(123);
            }

            if (!DCTuxedo.a[25]) {
               h = f.a(124);
            }

            if (!DCTuxedo.a[26]) {
               i = f.a(125);
            }

            if (!DCTuxedo.a[30]) {
               j = f.a(126);
            }

            if (!DCTuxedo.a[32]) {
               l = f.a(121);
            }

            k = f.a(119);
            aC = 0;
            return;
         }

         if (var0 == 7) {
            if (!DCTuxedo.a[20]) {
               DCTuxedo.a[20] = true;
               DCTuxedo.a(f.a(120));
               DCTuxedo.e();
               aC = 1;
               return;
            }
         } else if (var0 == 12) {
            b.a();
         }
      }
   }

   private static void o() {
      av = 1;
      aw = 1;
      aA = 1;
      aB = 0;
      at = 0;
      az = 0;

      try {
         aq = 0;
         a = (int[][])null;
         a(f.a(65538), 45 + a(3), false, 3);
         f.a(f.a);
      } catch (Exception var1) {
      }

      p();

      for (int var0 = 0; var0 < aq; var0++) {
         if (a[var0][2] > 1) {
            k(var0);
         }
      }

      b(1);
      q = ah;
      r = ai;
   }

   private static void b(Graphics var0, int var1, int var2, int var3) {
      int var4;
      if ((var4 = Math.abs(var3)) > 6) {
         var4 = 6;
      }

      if (var3 < 0) {
         e[7].b(var4 - 1);
         e[7].a(var0, var1, var2);
      } else {
         if (var3 > 0) {
            e[5].b(var4 - 1);
            e[5].a(var0, var1, var2);
         }
      }
   }

   private static final int e() {
      int var0 = a[aw][0];
      int var1 = a[aw][1];
      int var2 = a[av][0];
      int var3 = a[av][1];
      if (var0 == var2) {
         return var1 < var3 ? 0 : 2;
      } else if (var1 == var3) {
         return var0 < var2 ? 3 : 1;
      } else {
         return -1;
      }
   }

   public static final void d(Graphics var0) {
      int var1 = q;
      int var2 = r;
      h(var0);
      boolean var3 = true;
      switch (aa) {
         case 0:
            if (a() && a[ar][2] > 0 && f) {
               int var14 = a[ar][0] - var1;
               int var17 = a[ar][1] - var2 + -2;
               if ((as & 1) != 0) {
                  e[0].a(var0, var14, var17);
               }

               if ((as & 2) != 0) {
                  e[1].a(var0, var14, var17);
               }

               if ((as & 4) != 0) {
                  e[2].a(var0, var14, var17);
               }

               if ((as & 8) != 0) {
                  e[3].a(var0, var14, var17);
               }
            }
            break;
         case 1:
         case 5:
         case 10:
            int var13 = DCTuxedo.b >> 1;
            int var15 = DCTuxedo.a >> 1;
            b(var0, true);
            var15 += DCTuxedo.a >> 2;
            if (az < 500) {
               int var9 = a[aw][2];
               if (ax < 0 && var9 < 0 || ax > 0 && var9 > 0) {
                  if (var9 < 0) {
                     var9--;
                  } else {
                     var9++;
                  }
               }

               if (var9 < 0) {
                  var9 = -var9;
                  boolean var10 = false;
                  switch (var9) {
                     case 6:
                        e[27].a(var0, var13 + 20, var15 - 20);
                     case 5:
                        e[27].a(var0, var13 - 20, var15 - 20);
                     case 4:
                        e[27].a(var0, var13, var15 - 20);
                     case 3:
                        e[27].a(var0, var13 + 20, var15);
                     case 2:
                        e[27].a(var0, var13 - 20, var15);
                     case 1:
                        e[27].a(var0, var13, var15);
                  }
               } else if (var9 > 0) {
                  boolean var21 = false;
                  switch (var9) {
                     case 6:
                        e[26].a(var0, var13 + 15, var15 - 15);
                     case 5:
                        e[26].a(var0, var13 - 15, var15 - 15);
                     case 4:
                        e[26].a(var0, var13, var15 - 15);
                     case 3:
                        e[26].a(var0, var13 + 15, var15);
                     case 2:
                        e[26].a(var0, var13 - 15, var15);
                     case 1:
                        e[26].a(var0, var13, var15);
                  }
               }

               e[21].a(var0, var13, var15);
            } else {
               for (int var12 = 0; var12 < 2; var12++) {
                  int var20;
                  if (var12 == 0) {
                     var20 = ax;
                  } else {
                     var20 = ay;
                  }

                  byte var11;
                  byte var22;
                  if (var20 < 0) {
                     var20 = -var20;
                     var22 = 23;
                     var11 = 20;
                  } else {
                     var22 = 22;
                     var11 = 15;
                  }

                  switch (var20) {
                     case 6:
                        e[var22].a(var0, var13 + var11, var15 - var11);
                     case 5:
                        e[var22].a(var0, var13 - var11, var15 - var11);
                     case 4:
                        e[var22].a(var0, var13, var15 - var11);
                     case 3:
                        e[var22].a(var0, var13 + var11, var15);
                     case 2:
                        e[var22].a(var0, var13 - var11, var15);
                     case 1:
                        e[var22].a(var0, var13, var15);
                        break;
                  }
               }

               if (az < 1500) {
                  e[20].a(var0, var13, var15);
               }
            }
         case 2:
         case 4:
         case 6:
         case 7:
         case 12:
         case 14:
         default:
            break;
         case 3:
         case 8:
         case 9:
            a(var0, a, Z);
            var3 = false;
            break;
         case 11:
            if (!g) {
               int var4 = a[ar][0] - var1;
               int var5 = a[ar][1] - var2 + -2;
               byte var18 = 13;
               if (!a()) {
                  var18 += 2;
               }

               if (aB != 0) {
                  e[var18].a(var0, var4, var5);
               }
            }
            break;
         case 13:
            a(var0, b, 1001);
            var3 = false;
            break;
         case 15:
            int var6 = a[av][0] - var1;
            int var7 = a[av][1] - var2 + -2;
            int var8 = e();
            if (a()) {
               var8 += 4;
            }

            c[var8].a(var0, var6, var7);
      }

      if (var3) {
         DCTuxedo.b(var0);
      }
   }

   private static void h(Graphics var0) {
      b(var0, 0, DCTuxedo.b, DCTuxedo.a, q, r);

      for (int var1 = 0; var1 < aq; var1++) {
         int var2 = a[var1][0] - q;
         int var3 = a[var1][1] - r + -2;
         if ((aa == 4 || aa == 0) && var1 == ar && a()) {
            if (a[var1][2] > 0 && f) {
               int var4 = a[var1][0] - q;
               int var5 = a[var1][1] - r + -2;
               if ((as & 1) != 0) {
                  e[0].a(var0, var4, var5);
               }

               if ((as & 2) != 0) {
                  e[1].a(var0, var4, var5);
               }

               if ((as & 4) != 0) {
                  e[2].a(var0, var4, var5);
               }

               if ((as & 8) != 0) {
                  e[3].a(var0, var4, var5);
               }
            }

            e[19].a(var0, var2, var3 - -2);
         }

         b(var0, var2, var3, a[var1][2]);
      }
   }

   public static final void e(int var0) {
      e[0].a(var0);
      e[1].a(var0);
      e[2].a(var0);
      e[3].a(var0);
      b(var0, q, r);
      if (az > 0) {
         az -= var0;
      }

      boolean var3 = true;
      switch (aa) {
         case 0:
            if (f) {
               if ((DCTuxedo.d & 4) != 0 && (as & 1) != 0) {
                  DCTuxedo.d &= -33;
                  int var7;
                  if ((var7 = a[ar][6]) != 0) {
                     j(ar, var7);
                  }
               }

               if ((DCTuxedo.d & 2) != 0 && (as & 2) != 0) {
                  DCTuxedo.d &= -65;
                  int var8;
                  if ((var8 = a[ar][7]) != 0) {
                     j(ar, var8);
                  }
               }

               if ((DCTuxedo.d & 1) != 0 && (as & 8) != 0) {
                  DCTuxedo.d &= -129;
                  int var9;
                  if ((var9 = a[ar][9]) != 0) {
                     j(ar, var9);
                  }
               }

               if ((DCTuxedo.d & 8) != 0 && (as & 4) != 0) {
                  DCTuxedo.d &= -257;
                  int var10;
                  if ((var10 = a[ar][8]) != 0) {
                     j(ar, var10);
                  }
               }

               if ((DCTuxedo.d & 16) != 0) {
                  f = false;
                  DCTuxedo.d &= -17;
                  e[19].b(0);
                  if (aC == 3) {
                     DCTuxedo.f();
                     aC = 0;
                  }
               }
            } else {
               if ((DCTuxedo.d & 4) != 0 && a[ar][6] > 0) {
                  k(a[ar][6]);
                  DCTuxedo.d &= -5;
                  if (aC == 1 || aC == 4 || aC == 6) {
                     DCTuxedo.f();
                     aC = 0;
                  }
               }

               if ((DCTuxedo.d & 2) != 0 && a[ar][7] > 0) {
                  k(a[ar][7]);
                  DCTuxedo.d &= -3;
                  if (aC == 1 || aC == 4 || aC == 6) {
                     DCTuxedo.f();
                     aC = 0;
                  }
               }

               if ((DCTuxedo.d & 1) != 0 && a[ar][9] > 0) {
                  k(a[ar][9]);
                  DCTuxedo.d &= -2;
                  if (aC == 1 || aC == 4 || aC == 6) {
                     DCTuxedo.f();
                     aC = 0;
                  }
               }

               if ((DCTuxedo.d & 8) != 0 && a[ar][8] > 0) {
                  k(a[ar][8]);
                  DCTuxedo.d &= -9;
                  if (aC == 1 || aC == 4 || aC == 6) {
                     DCTuxedo.f();
                     aC = 0;
                  }
               }

               if ((DCTuxedo.d & 16) != 0) {
                  if (a[ar][2] > 0) {
                     if (a[ar][2] > 1) {
                        if (h(ar) != 0) {
                           f = true;
                           e[19].b(1);
                           DCTuxedo.a[21] = true;
                           DCTuxedo.f();
                           aC = 0;
                           if (a() && !DCTuxedo.a[22]) {
                              aC = 3;
                              DCTuxedo.a(g);
                              DCTuxedo.e();
                           }
                        } else if (a()) {
                           aC = 4;
                           DCTuxedo.a(i);
                           DCTuxedo.e();
                        }

                        DCTuxedo.d &= -17;
                     } else if (a() && !DCTuxedo.a[30]) {
                        aC = 6;
                        DCTuxedo.a(j);
                        DCTuxedo.e();
                     }
                  } else if (a() && !DCTuxedo.a[25]) {
                     aC = 4;
                     DCTuxedo.a(h);
                     DCTuxedo.e();
                  }

                  if (aC == 8) {
                     DCTuxedo.n = 0;
                     DCTuxedo.f();
                  }
               }
            }
            break;
         case 1:
         case 10:
            if (az < 500) {
               e[21].a(var0);
               e[27].a(var0);
               e[26].a(var0);
            } else {
               e[20].a(var0);
               e[22].a(var0);
               e[23].a(var0);
            }
         case 2:
            if (az <= 0) {
               if (a() && DCTuxedo.a[22] && !DCTuxedo.a[32]) {
                  DCTuxedo.a[32] = true;
                  aC = 8;
                  DCTuxedo.a(l);
                  DCTuxedo.e();
               }

               if (aa == 10) {
                  DCTuxedo.i(10);
                  j(0);
               } else {
                  if (aa == 1) {
                     DCTuxedo.i(15);
                  }

                  if (!c(0)) {
                     j(0);
                  }
               }
            }
            break;
         case 3:
         case 8:
         case 9:
            var3 = false;
            Z += var0;
            a.a(var0);
            break;
         case 4:
            if (az <= 0) {
               if (c()) {
                  q();
               }
            } else {
               e[19].b(az / 250 % 2);
            }
            break;
         case 5:
            if (az < 500) {
               e[21].a(var0);
               e[27].a(var0);
               e[26].a(var0);
            } else {
               e[20].a(var0);
               e[22].a(var0);
               e[23].a(var0);
            }
         case 6:
            if (az <= 0 && !c(0)) {
               j(4);
            }
            break;
         case 7:
            if (az <= 0) {
               if (a()) {
                  j(0);
               } else {
                  j(4);
               }
            }
            break;
         case 11:
            byte var4 = 0;
            var4 = 13;
            if (!a()) {
               var4 += 2;
            }

            e[var4].a(var0);
            if (az <= 0 || g) {
               e[var4].b(0);
               if (aA > aq) {
                  s();
                  g = false;
               } else {
                  j(12);
               }
            }
            break;
         case 12:
            do {
               aA = g(aA);
            } while (aB == 0 && aA != -1);

            if (aA == -1) {
               s();
               g = false;
            } else {
               j(11);
            }
            break;
         case 13:
            var3 = false;
            b.a(var0);
         case 14:
         default:
            break;
         case 15:
            if (az <= 0) {
               c(av, aw);
            }

            int var5 = e();
            if (a()) {
               var5 += 4;
            }

            c[var5].a(var0);
      }

      if (var3) {
         DCTuxedo.f(var0);
      }
   }

   private static final boolean b(int var0) {
      int var1 = a[ar][2];
      int var2 = ar + aq + var0;

      for (int var3 = 0; var3 < aq - 1; var3++) {
         int var4 = (var2 - 1) % aq + 1;
         if (a[var4] != null) {
            int var5 = a[var4][2];
            if ((var1 > 0 && var5 > 0 || var1 < 0 && var5 < 0) && h(var4) != 0) {
               k(var4);
               if (a()) {
                  j(2);
               } else {
                  j(6);
               }

               return true;
            }
         }

         var2 += var0;
      }

      return false;
   }

   private static final void p() {
      a = new int[a.length][];
      aq = 1;
      a[0] = new int[10];

      for (int var2 = 0; var2 < a.length; var2++) {
         if (a[var2] == 0) {
            a[aq] = new int[10];
            int var0 = var2 % D;
            int var1 = var2 / D;
            a[aq][0] = var0 * B;
            a[aq][1] = var1 * C;
            aq++;
         }
      }

      for (int var11 = 0; var11 < aq; var11++) {
         int var9 = a[var11][0] / B;
         int var10 = a[var11][1] / C;

         for (int var3 = 0; var3 < aq; var3++) {
            if (var9 - 1 == a[var3][0] / B && var10 == a[var3][1] / C) {
               a[var11][9] = var3;
            }

            if (var9 + 1 == a[var3][0] / B && var10 == a[var3][1] / C) {
               a[var11][7] = var3;
            }

            if (var9 == a[var3][0] / B && var10 - 1 == a[var3][1] / C) {
               a[var11][6] = var3;
            }

            if (var9 == a[var3][0] / B && var10 + 1 == a[var3][1] / C) {
               a[var11][8] = var3;
            }
         }
      }

      int var12;
      int var13;
      switch (b) {
         case 1:
            var12 = aq / 2;
            var13 = aq - var12;
            break;
         case 2:
            var12 = aq * 65 / 100;
            var13 = aq - var12;
            break;
         case 3:
            var13 = aq * 65 / 100 - ab;
            var12 = aq - var13;
            if (var13 < 1) {
               var13 = 1;
               var12 = aq - 1;
            }

            new StringBuffer().append("bear territories = ").append(var12).append(" penguin territories = ").append(var13).toString();
            break;
         default:
            var13 = aq * 65 / 100;
            var12 = aq - var13;
      }

      int var4 = var12 * 3;
      int var5 = var13 * 3;
      new StringBuffer().append("bears = ").append(var4).append(" penguins = ").append(var5).toString();

      for (int var6 = 0; var6 < aq; var6++) {
         byte var7;
         if (var13 > var12) {
            var7 = 1;
            var13--;
            var5--;
         } else {
            var7 = -1;
            var12--;
            var4--;
         }

         int var8;
         do {
            var8 = a(aq);
         } while (a[var8][2] != 0);

         a[var8][2] = var7;
      }

      for (int var14 = 0; var14 < var5; var14++) {
         int var16 = a(aq);

         while (a[var16][2] < 0) {
            var16 = a(aq);
         }

         a[var16][2]++;
         if (a[var16][2] > 6) {
            a[var16][2] = 6;
         }
      }

      for (int var15 = 0; var15 < var4; var15++) {
         int var17 = a(aq);

         while (a[var17][2] > 0) {
            var17 = a(aq);
         }

         a[var17][2]--;
         if (a[var17][2] < -6) {
            a[var17][2] = -6;
         }
      }
   }

   private static final void q() {
      DCTuxedo.f();
      aC = 0;
      au = 0;
      boolean var0 = a();

      for (int var1 = 0; var1 < aq; var1++) {
         if (var0) {
            if (a[var1][2] > 0) {
               au++;
            }
         } else if (a[var1][2] < 0) {
            au++;
         }
      }

      if (b == 0) {
         au = au * 3 >> 1;
      } else if (b == 1) {
         au = au + (au >> 2);
      }

      au |= 1;
      b = null;
      b = new byte[aq];
      boolean var3 = false;

      label107:
      while (!var3) {
         boolean var2 = true;
         int var5 = 0;

         while (true) {
            if (var5 < aq) {
               if (var0) {
                  if (a[var5][2] > 0 && a[var5][2] + b[var5] < 6) {
                     int var7;
                     if ((var7 = i(var5)) != 0 && a(4) <= 2 || var7 == 0 && a(2) == 0) {
                        b[var5]++;
                        au--;
                     }

                     var2 = false;
                  }
               } else if (a[var5][2] < 0 && a[var5][2] - b[var5] > -6) {
                  int var4;
                  if ((var4 = i(var5)) != 0 && a(4) <= 2 || var4 == 0 && a(2) == 0) {
                     b[var5]++;
                     au--;
                  }

                  var2 = false;
               }

               if (au > 0) {
                  var5++;
                  continue;
               }

               var3 = true;
            }

            if (var2) {
               break label107;
            }
            break;
         }
      }

      if (var0) {
         for (int var6 = 0; var6 < aq; var6++) {
            if (a[var6][2] > 0) {
               k(var6);
            }
         }
      }

      aA = 1;
      j(12);
   }

   private static final void r() {
      if (a()) {
         for (int var0 = 0; var0 < aq; var0++) {
            if (a[var0][2] > 1 && h(var0) != 0) {
               return;
            }
         }

         DCTuxedo.a(k);
         DCTuxedo.e();
         aC = 7;
      }
   }

   private static final int g(int var0) {
      for (int var1 = var0; var1 < aq; var1++) {
         if (b[var1] > 0) {
            aB = b[var1];
            if (a[var1][2] < 0) {
               a[var1][2] = a[var1][2] - aB;
            } else {
               a[var1][2] = a[var1][2] + aB;
            }

            ar = var1;
            return var1 + 1;
         }
      }

      return -1;
   }

   private static int h(int var0) {
      return Math.abs(a[var0][2]) == 1 ? 0 : i(var0);
   }

   private static int i(int var0) {
      int var1 = 0;
      int var2 = a[var0][2];

      for (int var5 = 0; var5 < 4; var5++) {
         int var3;
         if ((var3 = a[var0][6 + var5]) != 0) {
            int var4 = a[var3][2];
            if (var2 > 0 && var4 < 0 || var2 < 0 && var4 > 0) {
               var1 |= 1 << var5;
            }
         }
      }

      return var1;
   }

   private static void j(int var0) {
      if (var0 == 0) {
         r();
      }

      aa = var0;
      az = g[var0];
      if (!g) {
         a(a[ar][0] - (DCTuxedo.b >> 1), a[ar][1] - (DCTuxedo.a >> 1), az);
      }

      f();
   }

   private static final void s() {
      j(7);
      at++;
      int var0 = -1;
      int var1 = a[ar][2];

      for (int var2 = 0; var2 < aq; var2++) {
         int var3 = a[var2][2];
         if (var1 > 0 && var3 < 0 || var1 < 0 && var3 > 0) {
            var0 = var2;
            if (h(var2) != 0) {
               k(var2);
               return;
            }
         }
      }

      k(var0);
   }

   private static final boolean c(int var0) {
      if (!b() && var0 == 0) {
         return false;
      } else {
         if (var0 == 1 || var0 == 0 && a()) {
            String var2;
            if (b == 3) {
               var2 = f.a(f.a(117), new String[]{"" + (ab + 1)});
            } else {
               var2 = f.a(115);
            }

            a = DCTuxedo.a(null, var2);
            a.a();
            Z = 0;
            j(3);
            d = true;
         } else {
            String var1;
            if (b == 3) {
               var1 = f.a(f.a(118), new String[]{"" + ab});
            } else {
               var1 = f.a(116);
            }

            a = DCTuxedo.a(null, var1);
            a.a();
            Z = 0;
            j(8);
            d = true;
         }

         return true;
      }
   }

   private static final boolean b() {
      int var0 = a[1][2];

      for (int var1 = 2; var1 < aq; var1++) {
         int var2 = a[var1][2];
         if (var0 > 0 && var2 < 0 || var0 < 0 && var2 > 0) {
            return false;
         }
      }

      return true;
   }

   private static final void j(int var0, int var1) {
      for (int var2 = 0; var2 < 8; var2++) {
         c[var2].b(0);
      }

      av = var0;
      aw = var1;
      j(15);
   }

   private static final boolean c(int var0, int var1) {
      if (a() && aC == 3) {
         DCTuxedo.a[22] = true;
         DCTuxedo.f();
         aC = 0;
      }

      f = false;
      e[19].b(0);
      int var2 = a[var0][2];
      int var3 = a[var1][2];
      int var4 = var2 < 0 ? -1 : 1;
      e[22].b(0);
      e[23].b(0);
      ax = var2;
      ay = var3;
      var2 = Math.abs(var2) - 1;
      var3 = Math.abs(var3);
      int var5 = 0;
      int var6 = 0;

      for (int var7 = 0; var7 < var2 + 1; var7++) {
         var5 += 1 + a(5);
      }

      for (int var11 = 0; var11 < var3; var11++) {
         var6 += 1 + a(5);
      }

      if (var5 > var6) {
         a[var0][2] = var4;
         int var12 = a(var3);
         if (var4 < 0) {
            a[var1][2] = var2 * var4 + var12;
            if (a[var1][2] >= 0) {
               a[var1][2] = -1;
            }
         } else {
            a[var1][2] = var2 * var4 - var12;
            if (a[var1][2] <= 0) {
               a[var1][2] = 1;
            }
         }

         if (a()) {
            j(1);
         } else {
            j(5);
         }

         as = h(ar);
         return true;
      } else {
         a[var0][2] = var4;
         int var8 = a(var2 + 1);
         if (a[var1][2] < 0) {
            a[var1][2] = a[var1][2] + var8;
            if (a[var1][2] >= 0) {
               a[var1][2] = -1;
            }
         } else {
            a[var1][2] = a[var1][2] - var8;
            if (a[var1][2] <= 0) {
               a[var1][2] = 1;
            }
         }

         if (a()) {
            j(10);
         } else {
            j(5);
         }

         as = h(ar);
         return false;
      }
   }

   private static void k(int var0) {
      d = false;
      ar = var0;
      as = h(ar);
      e[0].b(0);
      e[1].b(0);
      e[2].b(0);
      e[3].b(0);
      a(a[ar][0] - (DCTuxedo.b >> 1), a[ar][1] - (DCTuxedo.a >> 1), az);
      if (as != 0 && a[ar][2] > 0) {
         if (a() && !DCTuxedo.a[21] && aa != 12 && aa != 11 && aC == 0) {
            DCTuxedo.a(f);
            DCTuxedo.e();
            aC = 2;
            return;
         }
      } else if (a() && aC == 2) {
         DCTuxedo.f();
         aC = 0;
      }
   }

   private static boolean c() {
      int var1;
      if (as != 0) {
         for (int var0 = var1 = a(4); var0 < var1 + 4; var0++) {
            int var2 = var0 % 4;
            if ((as & 1 << var2) != 0) {
               int var3 = a[ar][6 + var2];
               if (Math.abs(a[var3][2]) == Math.abs(a[ar][2]) && a(2) == 0) {
                  j(ar, var3);
                  return false;
               }

               if (Math.abs(a[var3][2]) < Math.abs(a[ar][2])) {
                  j(ar, var3);
                  return false;
               }
            }
         }
      }

      int var8 = a[ar][2];
      var1 = ar + aq;

      for (int var10 = 0; var10 < aq - 1; var10++) {
         int var11 = (var1 - 1) % aq;
         int var4 = a[var11][2];
         if ((var8 > 0 && var4 > 0 || var8 < 0 && var4 < 0) && h(var11) != 0) {
            for (int var7 = 0; var7 < 4; var7++) {
               int var5;
               if ((var5 = a[var11][6 + var7]) != 0) {
                  int var6 = a[var5][2];
                  if ((var4 > 0 && var6 < 0 || var4 < 0 && var6 > 0) && Math.abs(var6) < Math.abs(var4)) {
                     k(var11);
                     return false;
                  }
               }
            }
         }

         var1++;
      }

      return true;
   }

   private static void l(int var0) {
      b = (byte)var0;
      if (var0 == 3) {
         ab = 0;
      }

      p();

      for (int var1 = 0; var1 < aq; var1++) {
         if (a[var1][2] > 1) {
            k(var1);
         }
      }

      b(1);
      q = ah;
      r = ai;
   }

   public static final void d(int var0, int var1) {
      if (var1 == 3 && var0 == 9) {
         DCTuxedo.d(4);
      }

      if (aa == 13) {
         boolean var2 = false;
         b.c(var0, var1);
         if (var1 == 3) {
            if (var0 == 0) {
               var2 = true;
            } else if (var0 == 5) {
               d.a(65539, -1, false);
               DCTuxedo.j = true;
               DCTuxedo.d(2);
            }
         }

         if (var1 == 0 && f.a(var0) == 53) {
            var2 = true;
         }

         if (var2) {
            int var3 = b.h;
            l(b.h);
            aa = 0;
            f();
            return;
         }
      } else if (aa == 9) {
         a.c(var0, var1);
         if (var1 == 0 && f.a(var0) == 53 || var1 == 3 && var0 == 1) {
            j(0);
            return;
         }
      } else if (aa != 5 && aa != 1 && aa != 10) {
         if (aa == 15) {
            if (var1 == 3 && var0 == 14 || var1 == 0 && f.a(var0) == 53) {
               az = 0;
               c(av, aw);
               az = 0;
               return;
            }
         } else if (aa != 6 && aa != 12 && aa != 11) {
            if (aa == 8 || aa == 3) {
               if (var1 == 3 && var0 == 1 || var1 == 0 && f.a(var0) == 53) {
                  DCTuxedo.p = 0;
                  DCTuxedo.n = 0;
                  if (aa == 3 && b == 3) {
                     ab++;
                     o();
                     j(0);
                     return;
                  }

                  d.a(65539, -1, false);
                  DCTuxedo.j = true;
                  DCTuxedo.d(2);
                  return;
               }

               a.c(var0, var1);
               return;
            }

            if (var1 == 3 && aa == 0 && var0 == 204) {
               if (aC == 7) {
                  DCTuxedo.f();
                  aC = 0;
               }

               DCTuxedo.a[21] = true;
               DCTuxedo.f();
               aC = 0;
               q();
            }

            if (var1 == 0) {
               switch (f.a(var0)) {
                  case 48:
                     if (DCTuxedo.c) {
                        c(2);
                     }
                  case 49:
                  case 51:
                  case 55:
                  default:
                     break;
                  case 50:
                     DCTuxedo.d |= 4;
                     break;
                  case 52:
                     DCTuxedo.d |= 1;
                     break;
                  case 53:
                     DCTuxedo.d |= 16;
                     break;
                  case 54:
                     DCTuxedo.d |= 2;
                     break;
                  case 56:
                     DCTuxedo.d |= 8;
                     break;
                  case 57:
                     if (DCTuxedo.c) {
                        c(1);
                     }
               }
            }

            if (var1 == 1) {
               switch (f.a(var0)) {
                  case 50:
                     DCTuxedo.d &= -5;
                     return;
                  case 51:
                  case 55:
                  default:
                     break;
                  case 52:
                     DCTuxedo.d &= -2;
                     return;
                  case 53:
                     DCTuxedo.d &= -17;
                     break;
                  case 54:
                     DCTuxedo.d &= -3;
                     return;
                  case 56:
                     DCTuxedo.d &= -9;
                     return;
               }
            }
         } else if (var1 == 3 && var0 == 14 || var1 == 0 && f.a(var0) == 53) {
            g = true;
            return;
         }
      } else if (var1 == 3 && var0 == 14 || var1 == 0 && f.a(var0) == 53) {
         az = 0;
         return;
      }
   }

   public static void f() {
      f.b();
      switch (aa) {
         case 0:
            if (DCTuxedo.a[32]) {
               f.b(204, 0);
            }

            f.b(9, 0);
            return;
         case 1:
         case 5:
         case 10:
         case 11:
         case 12:
         case 15:
            if (!g) {
               f.b(14, 0);
            }

            f.b(9, 0);
            return;
         case 3:
         case 8:
            f.b(1, 0);
         case 2:
         case 4:
         case 6:
         case 7:
         case 9:
         case 14:
         default:
            f.b(9, 0);
            return;
         case 13:
            b.a();
      }
   }

   public static final void g() {
      if (b == null) {
         b = Image.createImage(DCTuxedo.b, DCTuxedo.a);
         System.gc();
      }
   }

   private static final int a(Graphics var0, int var1, int var2, int var3, int var4) {
      int var5 = 0;
      b var6 = j;
      byte var7 = 10;
      int var8 = var4;
      int var10 = 1500 - var3;
      int var11 = 0;
      if (var10 > 375) {
         if (var10 > 1125) {
            var11 = 255 - (var10 - 1125 << 8) / 375;
         } else {
            var11 = 255;
         }
      } else {
         var11 = (var10 << 8) / 375;
      }

      int var12 = 256 + (var11 * 512 >> 8);
      if (var0 != null) {
         int var15 = 255 * var10 + 95 * var3;
         int var16 = 252 * var10 + 32 * var3;
         int var17 = 126 * var10 + 0 * var3;
         var0.setColor(var15 / 1500 << 16 | var16 / 1500 << 8 | var17 / 1500);
         int var18 = a(null, 0, 0, var3, var4);
         var1 -= var18 >> 1;
         int var19 = var6.g() * var12 >> 8;
         var2 -= var19 >> 1;
      }

      boolean var13 = true;

      do {
         int var14 = 0;
         int var25 = var8;
         if (var13) {
            var25 = 10;
         }

         var6.b(var25);
         short[] var26 = var6.a();
         int var27 = var2 - var6.e();
         int var30 = var6.c + var26[var6.c] * 5;
         int var34 = var26[++var30];

         while (--var34 >= 0) {
            var30 += 3;
            int var20 = var26[++var30];
            int var21 = var26[++var30];
            int var22 = (var20 + var26[++var30]) * var12 >> 8;
            int var23 = (var21 + var26[++var30]) * var12 >> 8;
            var20 = var20 * var12 >> 8;
            var14 = Math.max(var14, var22);
            if (var0 != null) {
               var21 = var21 * var12 >> 8;
               var0.fillRect(var1 + var20, var27 + var21, var22 - var20, var23 - var21);
            }
         }

         if (var13) {
            var13 = false;
            var14 += var12 >> 8;
         }

         var1 += var14;
         var5 += var14;
      } while ((var7 /= 10) > 0);

      return var5;
   }

   public static final void h() {
      if (DCTuxedo.f) {
         a = b.a(393255, 0, 1);
      } else {
         if (a != null) {
            switch (a[DCTuxedo.g][5]) {
               case 0:
                  a = b.a(196772, 0, 1);
                  break;
               case 1:
                  a = b.a(196777, 0, 1);
                  break;
               default:
                  a = b.a(196768, 0, 1);
            }

            e = b.a(196770, 0, 1);
         }
      }
   }

   public static final void i() {
      int var0 = 0;
      int var1 = 0;
      if (l != null) {
         var0 = l.g();
         var1 = l.d();
      }

      int var2 = k.f() * 3 + 4;
      int var3 = Math.max(var0, k.g());
      int var4 = 0;
      c = Image.createImage((var4 = 5 + (m.f() + -1 << 1)) + n.f() + -1 + (n.f() + -1 << 1) + n.f() + -1 + var1, var3);
      d = Image.createImage(var2, var3);
      a = f.a(127);
      b = f.a(129);
      c = f.a(128);
      f.a(DCTuxedo.d ? 134 : 132);
      f.a(133);
      d = f.a(135);
      if (!DCTuxedo.d) {
         e = f.a(130);
      } else {
         e = f.a(131);
      }

      h = DCTuxedo.b[DCTuxedo.g] >= 2;
   }

   public static final int a(int var0, int var1, int var2, int var3, boolean var4) {
      byte var5 = a(var0, var1, var2);
      int var6;
      int var7;
      int var9;
      int var10 = (var9 = (var7 = (var6 = 255 + var0 * 128) + 200) + 900 + 200) + 1200 + 500 + 400;
      if (var4) {
         var3 = var10;
      } else {
         if (var3 < 0) {
            return var10;
         }

         if (var3 > var10) {
            return var10;
         }
      }

      Graphics var11;
      (var11 = c.getGraphics()).setClip(0, 0, c.getWidth(), c.getHeight());
      var11.setColor(13757951);
      var11.fillRect(0, 0, c.getWidth(), c.getHeight());
      int var12 = c.getHeight() >> 1;
      int var13 = c.getWidth() - 5;
      int var15 = var1;
      if (h) {
         var15 = var2;
      }

      if (var3 > 255 && var3 < var6) {
         var0 = (var3 - 255) / 128;
      }

      var13 -= m.f() + -1 << 1;
      if (var3 > 255) {
         a(var11, m, var15, var13, var12);
      }

      n.b(11);
      var13 -= n.f() + -1;
      if (var3 > 255) {
         n.a(var11, var13, var12);
      }

      var13 -= n.f() + -1 << 1;
      if (var3 > 255) {
         a(var11, n, var0, var13, var12);
      }

      var13 -= n.f() + -1;
      if (l != null && var3 > 255) {
         l.a(var11, var13, var12);
      }

      (var11 = d.getGraphics()).setClip(0, 0, d.getWidth(), d.getHeight());
      var11.setColor(13757951);
      var11.fillRect(0, 0, d.getWidth(), d.getHeight());
      if (!DCTuxedo.g) {
         int var16;
         int var17 = (var16 = k.f()) * 3 + 4;
         int var18 = (d.getWidth() >> 1) - (var17 >> 1) + (var16 >> 1);
         int var19 = d.getHeight() >> 1;
         if (var3 > var7 + 200) {
            k.b(0);

            for (int var20 = 0; var20 < 3; var20++) {
               k.a(var11, var18, var19);
               var18 += var16;
            }
         }

         for (int var31 = 0; var31 < var5; var31++) {
            int var21 = var9 + var31 * 400;
            var18 = (d.getWidth() >> 1) - (var17 >> 1) + (var16 >> 1);
            if (var3 > var21 + 350) {
               k.b(1);
               var18 += var16 * var31;
               k.a(var11, var18, var19);
            }

            var18 = (d.getWidth() >> 1) - (var17 >> 1) + (var16 >> 1);
            if (var3 > var21 && var3 < var21 + 500) {
               var18 += var16 * var31;
               o.b(Math.min(6, (var3 - var21) / 71));
               o.a(var11, var18, var19);
            }
         }
      }

      return var10;
   }

   private static int a(Graphics var0, b var1, int var2, int var3, int var4) {
      if (var2 > 99) {
         var2 = 99;
      }

      if (var2 > 99) {
         var2 = 99;
      }

      int var6 = var1.f() - 1;
      int var7 = var1.g();
      if (var2 > 9) {
         int var5 = var2 / 10;
         var2 %= 10;
         var1.b(var5);
         var1.a(var0, var3, var4);
      } else {
         var1.b(0);
         var1.a(var0, var3, var4);
      }

      var1.b(var2);
      var1.a(var0, var3 + var6, var4);
      return var7;
   }

   public static final void d(int var0, int var1, int var2) {
      ac = 0;
      byte var3 = a(var0, var1, var2);
      if (c == null) {
         c = new l();
         c.a(1, 4, 1);
         c.a = true;
         c.a(2);
      }

      if (var3 == 3) {
         c.a(0, 1, b, null, -1);
      } else if (var3 == 0) {
         c.a(0, 1, c, null, -1);
      } else {
         c.a(0, 1, a, null, -1);
      }

      c.a(1, 1, null, new Image[]{c}, -1);
      if (!DCTuxedo.g) {
         c.a(2, 1, null, new Image[]{d}, -1);
      } else {
         c.a(2, -1, null, null, -1);
      }

      c.a(1, 0);
      c.a(200, 1);
      c.b(DCTuxedo.a[0], DCTuxedo.a[1], DCTuxedo.a[1]);
      DCTuxedo.a(c, 5, DCTuxedo.a >> 2, DCTuxedo.b - 10, DCTuxedo.a >> 1);
      int var4 = 0;
      if (DCTuxedo.d) {
         var4 = 0 + d() * 5;
      } else {
         var4 = (var4 = 0 + L * 1) + b() * 5 + I * 10 + J * 15 + K * 20 + g.f * 10;
      }

      int var5 = 0;

      for (int var6 = 1; var6 < DCTuxedo.c.length; var6++) {
         var5 += DCTuxedo.c[var6];
      }

      int var10 = DCTuxedo.c[DCTuxedo.g];
      if (var4 > var10) {
         var5 = var5 - var10 + var4;
         var10 = var4;
      }

      String[] var7 = new String[]{
         DCTuxedo.d ? Integer.toString(d()) : Integer.toString(b()),
         Integer.toString(I),
         Integer.toString(J),
         Integer.toString(K),
         Integer.toString(L),
         Integer.toString(g.f),
         Integer.toString(var4),
         Integer.toString(var10),
         Integer.toString(var5)
      };
      d = new l();
      d.a(1, 2, 1);
      d.a(2);
      d.a(1, 0);
      d.a(5, 1);
      d.a(0, 1, d, null, -1);
      d.a(1, 1, f.a(e, var7), null, -1);
      d.b(DCTuxedo.a[0], DCTuxedo.a[1], DCTuxedo.a[1]);
      DCTuxedo.a(d, 5, DCTuxedo.a >> 2, DCTuxedo.b - 10, DCTuxedo.a >> 1);
   }

   private static void t() {
      o.b(0);
   }

   public static final void a(Graphics var0, int var1, int var2, boolean var3, b var4) {
      int var6 = (n.g() << 1) / 3 + 7;
      int var8 = DCTuxedo.b - 5;
      var8 -= m.f() + -1 << 1;
      a(var0, m, var2, var8, var6);
      n.b(11);
      var8 -= n.f() + -1;
      n.a(var0, var8, var6);
      var8 -= n.f() + -1 << 1;
      a(var0, n, var1, var8, var6);
      var8 -= n.f() + -1;
      if (var4 != null) {
         var4.a(var0, var8, var6);
      }

      if (var3 && !o.a()) {
         int var5;
         var6 = (var5 = f()) >> 16;
         int var7 = var5 & 0xFF;
         o.a(var0, var6, var7);
      }
   }

   private static int f() {
      int var0 = DCTuxedo.b - 5 - (n.f() - 1 << 2);
      int var1 = (n.g() << 1) / 3 + 7;
      return var0 << 16 | var1;
   }

   public static final byte a(int var0, int var1, int var2) {
      byte var3 = 0;
      int var4 = var1 + (var2 - var1) / 2;
      if (var0 == var2) {
         var3 = 3;
      } else if (var0 >= var4) {
         var3 = 2;
      } else if (var0 >= var1 && var0 < var4) {
         var3 = 1;
      }

      return var3;
   }
}
