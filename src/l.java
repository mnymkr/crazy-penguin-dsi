import java.util.Vector;
import javax.microedition.lcdui.Font;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;

public final class l {
   private static b a;
   private static b b;
   private static int i;
   private static int j;
   public static int a;
   private int k;
   private int l;
   private int m;
   private int n;
   private int o;
   private int p;
   private int q;
   public boolean a;
   public int b = 11227161;
   private int r;
   private int s;
   private int t;
   private static c a;
   private static c b;
   private static c c;
   private c d;
   private int u;
   private c e;
   private int v;
   private c f;
   private int w;
   private static Font a;
   private static c g;
   private int x;
   private boolean b;
   private boolean c;
   private boolean d;
   private boolean e;
   private int y;
   private int z;
   private int A;
   private int B;
   public int c;
   private int C;
   private int D;
   private int E;
   private int F;
   private int G;
   private int H;
   private int I;
   private int J;
   public int d;
   public int e;
   public int f;
   public int g;
   private int K;
   private boolean f;
   private final int[] a = new int[2];
   private final int[] b = new int[2];
   private boolean g;
   private int L;
   private int M;
   private int N;
   private int O;
   private String a;
   private String[] a;
   private Image a;
   private b c;
   private int P;
   private int Q;
   private int R;
   private int S;
   private int T;
   private int U;
   private int V;
   private int W;
   private int X;
   private int[] c;
   private int[] d;
   private int[] e;
   private int[] f;
   private int[] g;
   private Image[][] a;
   private b[] a;
   private String[] b;
   private String[][] a;
   public int h;
   private int[] h;
   private int[] i;
   private int Y;
   private int Z;
   private int aa;
   private int ab;
   private int ac;
   private int[] j;
   private int[] k;
   private int[] l;
   private int[] m;
   private String[][] b;
   private Image[][] b;
   private b[] b;
   private int ad;
   private int[] n;
   private StringBuffer[] a;
   private char[] a;
   private int ae;
   private boolean h;
   private int af;
   private boolean i;
   private int ag;
   private int ah;
   private int ai;

   private static final int b() {
      return 1;
   }

   public static void a(c var0, c var1, c var2) {
      a = var0;
      b = var1;
      c = var2;
   }

   public static void a(b var0, b var1) {
      a = var0;
      b = var1;
      i = 0;

      for (int var2 = 0; var2 < var0.c(); var2++) {
         var0.a(var2, -1, true);
         i = Math.max(i, var0.g() + 2);
      }

      j = 0;

      for (int var3 = 0; var3 < var1.c(); var3++) {
         var1.a(var3, -1, true);
         j = Math.max(j, var1.g() + 2);
      }
   }

   public final void a(int var1, int var2, int var3) {
      this.a = false;
      this.J = var1;
      this.h = -1;
      this.k = 0;
      a = 0;
      this.X = var3;
      this.l = 0;
      this.L = var3;
      this.h = false;
      this.c = new int[var2];

      for (int var4 = 0; var4 < var2; var4++) {
         this.c[var4] = -1;
      }

      this.b = new String[var2];
      this.a = new String[var2][];
      this.i = new int[var2];
      this.h = new int[var2];
      this.a = new Image[var2][];
      this.a = new b[var2];
      this.K = var2;
      this.N = 1;
      this.g = false;
      this.ab = 1;
      this.b[0] = -1;
      this.b[1] = -1;
      this.b(a, b, c);
      this.a(3);
      this.G = f.e();
      this.H = f.a();
      this.I = f.c();
   }

   public final void a(int var1, int var2) {
      this.b[var2] = var1;
   }

   public final void a(int var1) {
      switch (var1) {
         case 1:
            this.b = true;
            this.y = 16777215;
            this.z = 16777215;
            this.d = false;
            this.e = false;
            this.c = 0;
            this.c = false;
            break;
         case 2:
            this.b = false;
            this.d = true;
            this.c = 0;
            this.c = false;
            break;
         case 3:
            this.b = false;
            this.e = false;
            this.y = 16746538;
            this.z = 16774535;
            this.d = true;
            this.A = 11579584;
            this.B = 1052704;
            this.c = 0;
            this.c = false;
            break;
         case 4:
            this.b = true;
            this.y = 16746538;
            this.z = 16774535;
            this.d = true;
            this.e = true;
            this.A = 11579584;
            this.B = 1052704;
            this.c = 0;
            this.c = true;
            break;
         case 5:
            this.b = true;
            this.y = 16746538;
            this.z = 16774535;
            this.d = false;
            this.e = true;
            this.c = 0;
            this.c = true;
         case 6:
         case 7:
         case 9:
         default:
            break;
         case 8:
            this.b = false;
            this.d = false;
            this.c = 0;
            this.e = false;
            this.c = false;
            break;
         case 10:
            this.b = true;
            this.y = 16777215;
            this.z = 16777215;
            this.d = false;
            this.e = false;
            this.c = 0;
            this.b = 9688060;
            this.c = false;
      }

      if (this.c) {
         this.C = 1;
         this.D = 1;
      } else {
         this.C = 6;
         this.D = 8;
      }

      this.x = var1;
   }

   public final void a(String var1, Image var2, int var3) {
      this.g = var1 != null || var2 != null;
      this.a = var1;
      this.a = var2;
      this.L = var3;
   }

   public final void a(int var1, int var2, String var3, Image[] var4, int var5) {
      if (this.c[var1] != -1) {
         this.b(var1);
      }

      this.c[var1] = var2;
      this.i[var1] = var5;
      this.a[var1] = var4;
      this.b[var1] = var3;
   }

   public final void a(int var1, int var2, String var3, b var4, int var5) {
      this.a(var1, var2, var3, null, var5);
      this.a[var1] = var4;
   }

   public final void a(int var1, int var2, String var3, String var4, Image[] var5, int var6, int var7) {
      this.a(var1, 3, var4, var5, var7);
      if (this.n == null) {
         this.n = new int[this.K];
         this.a = new StringBuffer[this.K];
      }

      if (this.a == null || var6 > this.a.length) {
         this.a = new char[var6];
      }

      this.a[var1] = new StringBuffer(var6);
      switch (var2) {
         case 0:
            this.n[var1] = 0;
            break;
         case 1:
            this.n[var1] = 1;
            break;
         case 2:
            this.n[var1] = 3;
            break;
         case 3:
            this.n[var1] = 2;
      }

      if (var3 != null) {
         this.a[var1].append(var3);
      }
   }

   private void a(int var1, String var2, Image[] var3, int var4, int var5, int var6) {
      this.a(var1, 4, var2, var3, var6);
      if (this.l == null) {
         this.l = new int[this.K];
         this.m = new int[this.K];
      }

      this.l[var1] = var4;
      this.m[var1] = var5 + 1;
   }

   public final void a(int var1, String var2, b var3, int var4, int var5, int var6) {
      this.a(var1, var2, null, var4, var5, var6);
      this.a[var1] = var3;
   }

   public final void b(int var1) {
      int var2;
      if ((var2 = this.c[var1]) != -1 && this.h == var1) {
         this.h = this.b(var1);
         if (this.h < var1) {
            this.h = this.c(var1);
         }
      }

      if (this.a != null) {
         this.a[var1] = null;
      }

      if (this.b != null) {
         this.b[var1] = null;
      }

      if (this.a != null) {
         this.a[var1] = null;
      }

      if (this.b != null) {
         this.b[var1] = null;
      }

      this.b[var1] = null;
      this.a[var1] = null;
      this.c[var1] = -1;
      if (this.b != null) {
         this.b[var1] = null;
      }
   }

   public final void b(c var1, c var2, c var3) {
      if (var1 != null) {
         this.d = var1;
         this.u = var1.b();
      }

      if (var2 != null) {
         this.e = var2;
         this.v = var2.b();
      }

      if (var3 != null) {
         this.f = var3;
         this.w = var3.b();
      }
   }

   public final void b(int var1, int var2) {
      if (this.c) {
         var1 -= 8;
         var2 -= 8;
      }

      this.f = var1;
      this.g = var2;
      this.T = this.C;
      this.V = var1 - (this.C << 1);
      this.b();
      this.c();
      if (this.J == 0) {
         this.Y = this.W / this.Z;
      }

      if (this.h == -1) {
         this.h = 0;
      }

      this.h = this.b(this.h);
      if (this.h != -1) {
         this.h = this.c(this.h);
      }

      this.k = 0;
      if (this.h != -1) {
         this.c(this.h);
      }
   }

   public final void a(int var1, int var2, int var3, int var4) {
      this.b(var3, var4);
      this.d = var1;
      this.e = var2;
   }

   public final void a() {
      this.d();
      a = 0;
      this.O = 0;
   }

   public final int[] a(int var1) {
      if (this.i && this.af > 0) {
         this.af -= var1;
      }

      this.ai += var1;
      this.i = true;
      if (a != 0 && this.m > this.W) {
         this.l += var1;
         int var2 = this.l * (this.v + 4) / 300;
         this.l = this.l - var2 * 300 / (this.v + 4);
         if (a == 2) {
            this.k -= var2;
         } else if (a == 1) {
            this.k += var2;
         }

         if (this.q == 2) {
            a = 0;
         } else {
            this.q = 1;
         }

         this.k = Math.max(this.k, 0);
         this.k = Math.min(this.k, this.m - this.W);
      }

      if (this.g) {
         this.d(var1);
      }

      for (int var4 = 0; var4 < this.K; var4++) {
         this.f(var4, var1);
      }

      if (this.J != 0) {
         int var5;
         if ((var5 = a == 2 ? 1 : 0) != a.a) {
            a.a(var5, -1, true);
         }

         int var3;
         if ((var3 = a == 1 ? 1 : 0) != b.a) {
            b.a(var3, -1, true);
         }

         a.a(var1);
         b.a(var1);
      }

      if (this.f) {
         this.f = false;
         return this.a;
      } else {
         return null;
      }
   }

   public final void a(Graphics var1, int var2, int var3) {
      if (this.c) {
         var2 += 4;
         var3 += 4;
      }

      int var4 = var1.getClipX();
      int var5 = var1.getClipY();
      int var6 = var1.getClipWidth();
      int var7 = var1.getClipHeight();
      int var8 = 0;
      int var9 = 0;
      int var10 = 0;
      int var11 = 0;
      int var13 = var3;
      int var14 = this.f;
      int var15 = this.g;
      if (this.g) {
         if (this.d) {
            var8 = this.E;
            var9 = this.F;
            var10 = this.G;
         } else {
            var8 = var2;
            var9 = var3;
            var10 = this.f;
         }

         var11 = this.Q;
      }

      if (this.g && this.e) {
         var1.setClip(var8, var9, var10, var11 + 0);
         this.a(var1, var8, var9, var10, var11);
         var13 = var3 + var11;
         var15 -= var11;
      }

      if (this.b) {
         var1.setClip(var2, var13, var14, var15);
         this.b(var1, var2, var13, var14, var15);
      }

      if (this.c) {
         if (!this.d && this.e) {
            var13 -= var11;
            var15 += var11;
         }

         int var16 = var2 - 4;
         int var17 = var13 - 4;
         int var18 = var14 + 8;
         int var19 = var15 + 8;
         this.c(var1, var16, var17, var18, var19);
      }

      int var23 = var3;
      if (this.g) {
         var8 += this.P;
         var1.setClip(var8, var9, var10, this.Q + 0);
         this.a(var1, var8, var9, var11);
         var23 = var3 + this.Q;
      }

      var1.setClip(var2, var23, this.f, this.g - this.Q);
      if ((this.X & 2) != 0 && this.m < this.W) {
         var3 += this.W - this.m >> 1;
      }

      if (this.J == 0) {
         for (int var24 = 0; var24 < this.K; var24++) {
            int var27 = var2 + this.T + this.d[var24 * 4 + 0];
            int var30 = this.d[var24 * 4 + 1] - this.k;
            int var20 = this.d[var24 * 4 + 2];
            int var21 = this.d[var24 * 4 + 3];
            if (var30 >= 0 && var30 + var21 <= this.W) {
               var30 += var3 + this.U;
               var1.setClip(var2 + this.T, var3 + this.U, this.V, this.W);
               this.a(var1, var24, var27, var30, var20, var21, var2);
            }
         }
      } else if (this.J == 1) {
         for (int var25 = 0; var25 < this.K; var25++) {
            int var28 = this.T + this.d[var25 * 4 + 0];
            int var32 = this.U + this.d[var25 * 4 + 1] - this.k;
            int var37 = this.d[var25 * 4 + 2];
            int var42 = this.d[var25 * 4 + 3];
            if (var32 + var42 >= this.U && var32 < this.U + this.W) {
               var1.setClip(var2 + this.T, var3 + this.U, this.V, this.W);
               this.a(var1, var25, var2 + var28, var3 + var32, var37, var42, var2);
            }
         }
      }

      boolean var26 = this.k > 0;
      boolean var29 = this.k + this.W < this.m;
      if (var26) {
         int var33 = var2 + this.n;
         int var38 = var3 + this.o;
         var33 -= a.f() >> 1;
         var38 -= a.g() >> 1;
         var1.setClip(var4, var5, var6, var7);
         a.a(var1, var33 + a.d(), var38 + a.e());
      }

      if (var29) {
         int var35 = var2 + this.n;
         int var40 = var3 + this.p;
         var35 -= b.f() >> 1;
         var40 -= b.g() >> 1;
         var1.setClip(var4, var5, var6, var7);
         b.a(var1, var35 + b.d(), var40 + b.e());
      }

      var1.setClip(var4, var5, var6, var7);
   }

   public final void a(Graphics var1) {
      this.a(var1, this.d, this.e);
   }

   public final void c(int var1, int var2) {
      int var3 = -1;
      if (!this.f) {
         switch (var2) {
            case 0:
               int var7 = f.a(var1);
               if (this.h) {
                  int var5 = this.n[this.h];
                  char[] var6;
                  if ((var6 = f.a(var1, var5)) != null) {
                     if (var1 == this.ah && this.af > 0 && var6.length > 1) {
                        this.ag++;
                        if (this.ag >= var6.length) {
                           this.ag = 0;
                        }

                        this.a[this.h].setCharAt(this.ae - 1, var6[this.ag]);
                     } else if (this.a[this.h].length() < this.a[this.h].capacity()) {
                        this.ag = 0;
                        this.a[this.h].insert(this.ae, var6[this.ag]);
                        this.ae++;
                     }

                     this.af = 750;
                     this.i = false;
                     this.ah = var1;
                  } else if (var7 == 52) {
                     if (this.h) {
                        this.ae = Math.max(this.ae - 1, 0);
                     }
                  } else if (var7 == 54) {
                     if (this.h) {
                        this.ae = Math.min(this.ae + 1, this.a[this.h].length());
                     }
                  } else if (var7 == 53) {
                     this.a(!this.h);
                  } else if (var1 == 8 && this.ae > 0) {
                     this.a[this.h].deleteCharAt(--this.ae);
                  }
               } else {
                  if (this.J == 0 && (this.c[this.h] == 4 || this.c[this.h] == 5) && this.h[this.h] != 1) {
                     int var8 = this.l[this.h];
                     if (var7 == 52) {
                        this.l[this.h]--;
                     } else if (var7 == 54) {
                        this.l[this.h]++;
                     }

                     if (this.c[this.h] == 4) {
                        this.l[this.h] = Math.max(Math.min(this.l[this.h], this.m[this.h] - 1), 0);
                     } else {
                        this.l[this.h] = (this.l[this.h] + this.m[this.h]) % this.m[this.h];
                     }

                     if (this.l[this.h] != var8) {
                        var3 = b();
                     }
                  }

                  if (var7 == 53) {
                     if (this.J == 0) {
                        if (this.h[this.h] != 1) {
                           if (this.c[this.h] == 0) {
                              var3 = b();
                           } else if (this.c[this.h] == 5 || this.c[this.h] == 4) {
                              this.l[this.h] = (this.l[this.h] + 1) % this.m[this.h];
                              var3 = b();
                           } else if (this.c[this.h] == 3) {
                              this.a(!this.h);
                              if (!this.h) {
                                 var3 = b();
                              }
                           }
                        }
                     } else {
                        var3 = 0;
                        var1 = this.b[0];
                     }
                  } else if (var7 == 50) {
                     if (this.J == 0) {
                        int var9;
                        if ((var9 = this.c(this.h)) != -1) {
                           a.a(1, -1, true);
                           this.c(var9);
                           this.d();
                        }
                     } else if (this.J == 1) {
                        a = 2;
                        this.q = 0;
                     }
                  } else if (var7 == 56) {
                     if (this.J == 0) {
                        int var10;
                        if ((var10 = this.b(this.h)) != -1) {
                           b.a(1, -1, true);
                           this.c(var10);
                           this.d();
                        }
                     } else if (this.J == 1) {
                        a = 1;
                        this.q = 0;
                     }
                  }
               }
               break;
            case 1:
               int var4 = f.a(var1);
               if (this.J == 0 && (var4 == 56 || var4 == 50)) {
                  a.a(0, -1, true);
                  b.a(0, -1, true);
               }

               if (this.q == 1) {
                  a = 0;
               } else {
                  this.q = 2;
               }
            case 2:
            default:
               break;
            case 3:
               if (this.J == 0) {
                  if (var1 == this.b[1]) {
                     var3 = 0;
                  }

                  if (this.h[this.h] != 1) {
                     if (var1 == 3 && this.c[this.h] == 3) {
                        this.a(true);
                     } else if (var1 == 1 && this.h) {
                        this.a(false);
                     } else if (var1 == 8 && this.h && this.ae > 0) {
                        this.a[this.h].deleteCharAt(--this.ae);
                     }

                     if (var1 == this.b[0]) {
                        if (this.c[this.h] == 4 || this.c[this.h] == 5) {
                           this.l[this.h] = (this.l[this.h] + 1) % this.m[this.h];
                        }

                        var3 = b();
                     }
                  }
               } else {
                  var3 = 0;
               }
         }
      }

      if (var3 != -1) {
         this.f = true;
         this.a[0] = var3;
         if (var3 == 1) {
            this.a[1] = this.i[this.h];
            return;
         }

         this.a[1] = var1;
      }
   }

   public final void c(int var1) {
      this.h = this.b(var1 - 1);
      if (this.h != -1) {
         this.ac = 0;
         this.aa = 0;
         this.ab = 0;
         if (this.m > this.W) {
            int var2 = this.k / this.Z;
            int var3 = this.m / this.Z;
            int var4 = this.d[var1 * 4 + 1] / this.Z;
            var2 = Math.min(Math.max(Math.min(Math.max(var2, var4 - (this.Y >> 1)), var4 - (this.Y - 1 >> 1)), 0), var3 - this.Y);
            this.k = var2 * this.Z;
         } else {
            this.k = 0;
         }

         this.ab = 0;
         this.aa = 0;
      }
   }

   public final int a() {
      return this.h;
   }

   public final void d(int var1, int var2) {
      this.l[var1] = var2;
   }

   public final int a(int var1) {
      return this.l[var1];
   }

   public final String a(int var1) {
      return this.c[var1] == 3 ? this.a[var1].toString() : null;
   }

   public static void a(Graphics var0, int var1, int var2, int var3, int var4, int var5, int var6, int var7) {
      if (var5 != var6) {
         int var8 = (var5 & 0xFF0000) >> 16;
         int var9 = (var5 & 0xFF00) >> 8;
         int var10 = var5 & 0xFF;
         int var11 = ((var6 & 0xFF0000) >> 16) - var8;
         int var12 = ((var6 & 0xFF00) >> 8) - var9;
         int var13 = (var6 & 0xFF) - var10;
         int var14 = 0;

         while (var14 < var4) {
            if (var14 + var7 > var4) {
               var7 = var4 - var14;
            }

            var0.setColor(var8 + var14 * var11 / (var4 - 1), var9 + var14 * var12 / (var4 - 1), var10 + var14 * var13 / (var4 - 1));
            var0.fillRect(var1, var2 + var14, var3, var7);
            var14 += var7;
         }
      } else {
         var0.setColor(var5);
         var0.fillRect(var1, var2, var3, var4);
      }
   }

   public static String[] a(String var0, c var1, int var2) {
      g = var1;
      return a(var0, var2, 0, 0, true);
   }

   private void b() {
      if (this.g) {
         int var1 = 0;
         int var2 = 0;
         if (this.a != null) {
            var1 = this.a.getWidth() + 8;
            var2 = this.a.getHeight();
         }

         if (this.c != null) {
            var1 = this.c.f() + 8;
            var2 = this.c.g();
         }

         this.S = var1;
         this.Q = Math.max(this.u, var2) + 2;
         int var3 = var1;
         int var4 = this.d ? this.G : this.f;
         if (this.a != null) {
            this.a = new String[]{this.a};
         }

         int var6 = 0;
         boolean var7 = false;
         if (this.a != null) {
            for (int var8 = 0; var8 < this.a.length; var8++) {
               String var9 = this.a[var8];
               int var10 = this.d.a(var9);
               var6 = Math.max(var6, var10);
            }

            var7 = true;
            this.a = null;
         }

         if (var7) {
            var6 = Math.min(var6, var4 - var1 - 8);
            this.R = var6 + 8;
            var3 = var1 + this.R;
         } else {
            this.R = 0;
         }

         this.P = 0;
         if ((this.L & 1) != 0) {
            this.P = var4 - var3 >> 1;
            return;
         }
      } else {
         this.Q = 0;
      }
   }

   private void c() {
      int var1 = this.g ? this.Q : this.D;
      this.U = var1;
      int var2 = this.F + this.H - this.I;
      int var3;
      int var4 = Math.min((var3 = this.e + this.g) - this.U - this.D, var2 - this.U);
      int var5 = Math.min(var3 - this.D - j, var2) - this.U - i;
      int var6 = 0;
      int var7 = 0;
      boolean var8 = false;
      boolean var9 = false;
      if (this.J == 0) {
         for (int var11 = 0; var11 < this.K; var11++) {
            Image[] var13;
            if ((var13 = this.a[var11]) != null) {
               for (int var14 = 0; var14 < var13.length; var14++) {
                  if (var13[var14] != null) {
                     var6 = Math.max(var6, var13[var14].getWidth() + 8);
                     var7 = Math.max(var7, var13[var14].getHeight() + 2);
                  }
               }
            }

            b var18;
            if ((var18 = this.a[var11]) != null) {
               for (int var22 = 0; var22 < var18.c(); var22++) {
                  var18.a(var22, -1, true);
                  var6 = Math.max(var6, var18.f() + 8);
                  var7 = Math.max(var7, var18.g() + 2);
               }
            }

            var8 |= this.c[var11] == 3;
            var9 |= this.c[var11] == 4 || this.c[var11] == 5;
            if (this.c[var11] == 5) {
               if ((var13 = this.b[var11]) != null) {
                  for (int var23 = 0; var23 < var13.length; var23++) {
                     if (var13[var23] != null) {
                        var7 = Math.max(var7, var13[var23].getHeight() + 2);
                     }
                  }
               }

               b var20;
               if ((var20 = this.b[var11]) != null) {
                  for (int var24 = 0; var24 < var20.c(); var24++) {
                     var20.a(var24, -1, true);
                     var7 = Math.max(var7, var20.g() + 2);
                  }
               }
            }
         }
      }

      this.d = new int[this.K * 4];
      this.g = new int[this.K];
      this.f = new int[this.K];
      if (this.J == 1) {
         this.e = new int[this.K];
      }

      if (var9) {
         this.k = new int[this.K];
         this.j = new int[this.K];
      }

      if (this.J == 0) {
         this.Z = Math.max(var7, this.w + 2);
         if (var8) {
            this.ad = this.v + 1 + 5;
            this.Z = this.Z + this.ad;
         }
      }

      this.e(var6, var7);

      for (int var15 = 0; var15 < this.K; var15++) {
         if ((this.X & 1) != 0) {
            this.d[var15 * 4 + 0] = this.V - this.d[var15 * 4 + 2] >> 1;
         }
      }

      boolean var16 = false;

      do {
         if (var16) {
            this.U = var1 + i;
            this.W = var5;
            this.n = this.f >> 1;
            this.o = this.U - (i >> 1);
            this.p = this.U + this.W + (j >> 1);
         } else {
            this.W = var4;
         }

         if (this.J == 1) {
            this.U++;
            this.W -= 2;
            int var12 = this.v + 4;
            this.U = this.U + (this.W % var12 >> 1);
            this.W = this.W / var12 * var12;
         }

         int var17 = 0;

         for (int var21 = 0; var21 < this.K; var21++) {
            this.d[var21 * 4 + 1] = var17;
            var17 += this.d[var21 * 4 + 3];
            if (this.J == 1 && var17 != 0) {
               if (this.a) {
                  var17 += 5;
               } else {
                  var17 = ((var17 - 1) / (this.v + 4) + 1) * (this.v + 4);
               }
            }
         }

         if (this.K > 0) {
            this.m = this.d[(this.K - 1) * 4 + 1] + this.d[(this.K - 1) * 4 + 3];
         }

         if (var16) {
            var16 = false;
         } else if (this.m > this.W) {
            var16 = true;
         } else if (this.J == 0 && var5 / this.Z >= 3) {
            var16 = true;
         } else if (this.J == 1 && var5 / (this.v + 4) >= 3) {
            var16 = true;
         }
      } while (var16);
   }

   private void e(int var1, int var2) {
      for (int var3 = 0; var3 < this.K; var3++) {
         if (this.c[var3] != 6) {
            int var5 = 0;
            int var6 = 0;
            if (this.J != 0) {
               if (this.a[var3] != null) {
                  var5 = this.a[var3][0].getWidth() + 8;
                  var6 = this.a[var3][0].getHeight();
               }

               if (this.a[var3] != null) {
                  var5 = this.a[var3].f() + 8;
                  var6 = this.a[var3].g();
               }
            } else {
               var5 = var1;
               var6 = var2;
            }

            this.g[var3] = var5;
            int var7 = 0;
            int var8 = var6;
            if (this.c[var3] == 5) {
               int var9 = 0;
               Image[] var10;
               if ((var10 = this.b[var3]) != null) {
                  for (int var11 = 0; var11 < var10.length; var11++) {
                     if (var10[var11] != null) {
                        var9 = Math.max(var9, var10[var11].getWidth() + 8);
                     }
                  }
               }

               b var19;
               if ((var19 = this.b[var3]) != null) {
                  for (int var22 = 0; var22 < var19.c(); var22++) {
                     var19.a(var22, -1, true);
                     var9 = Math.max(var9, var19.f() + 8);
                  }
               }

               this.k[var3] = var9;
               int var20 = 0;
               if (this.b[var3] != null) {
                  for (int var23 = 0; var23 < this.b[var3].length; var23++) {
                     String var12;
                     if ((var12 = this.b[var3][var23]) != null) {
                        var20 = Math.max(var20, this.f.a(var12));
                     }
                  }

                  var20 += 8;
               }

               this.j[var3] = var20;
               var7 = 0 + var9 + var20;
            }

            if (this.c[var3] == 4) {
               int var17 = 6 + (this.m[var3] - 2) * 7 + 8;
               this.k[var3] = var17;
               this.j[var3] = 0;
               var7 += var17;
            }

            int var18 = 0;
            int var21 = 0;
            if (this.J == 1) {
               if (this.a[var3] != null) {
                  var18 = this.a[var3][0].getWidth() + 8;
                  var21 = (this.a[var3][0].getHeight() - 1) / (this.v + 4) + 1;
               }

               if (this.a[var3] != null) {
                  var18 = this.a[var3].f() + 8;
                  var21 = (this.a[var3].g() - 1) / (this.v + 4) + 1;
               }

               this.e[var3] = var21;
            }

            if (this.J == 0) {
               var7 += var5;
            }

            String[] var24 = this.a[var3];
            String var25;
            if ((var25 = this.b[var3]) != null) {
               if (this.J != 0) {
                  int var13 = this.V - 8 - var7;
                  g = this.J == 0 ? this.f : this.e;
                  var24 = a(var25, var13, var18, var21, true);
               } else {
                  var24 = new String[]{var25};
               }
            }

            if (var24 != null) {
               int var26 = 0;

               for (int var14 = 0; var14 < var24.length; var14++) {
                  String var15 = var24[var14];
                  int var16;
                  if (this.J != 0) {
                     var16 = this.e.a(var15);
                  } else {
                     var16 = this.f.a(var15);
                  }

                  if (var14 < var21) {
                     var16 += var18;
                  }

                  var26 = Math.max(var26, var16);
               }

               var26 = Math.min(var26, this.V - var7 - 8);
               this.f[var3] = var26 + 8;
               var7 += this.f[var3];
               int var28;
               if (this.J != 0) {
                  var28 = this.v * var24.length + 4 * var24.length;
               } else {
                  var28 = this.w + 2;
               }

               var8 = Math.max(var6, var28);
               this.b[var3] = null;
               this.a[var3] = var24;
            } else if (this.a[var3] == null && this.a[var3] == null) {
               var8 = 0;
            }

            if (this.J == 1 && var24 == null) {
               var7 += var5;
            }

            if (this.c[var3] == 5 || this.c[var3] == 4) {
               var7 = this.V;
            }

            if (this.J == 0 && var8 > 0) {
               var8 = this.Z;
            }

            this.d[var3 * 4 + 2] = var7;
            this.d[var3 * 4 + 3] = var8;
         }
      }
   }

   private void d(int var1) {
      if (this.c != null) {
         this.c.a(var1);
      }

      String[] var2 = null;
      if (this.a != null) {
         var2 = this.a;
      }

      if (var2 != null) {
         this.t = this.O;
         this.r = this.M;
         this.s = this.N;
         int var3 = this.d.a(var2[0]);
         this.b(var1, var3, this.R - 8);
         this.M = this.r;
         this.N = this.s;
         this.O = this.t;
      }
   }

   private void f(int var1, int var2) {
      if (this.a[var1] != null && this.a[var1] != null) {
         this.a[var1].a(var2);
      }

      if (this.b != null && this.b[var1] != null) {
         this.b[var1].a(var2);
      }

      if (var1 == this.h && this.a[var1] != null) {
         this.t = this.ac;
         String[] var3;
         if ((var3 = this.a[var1]) != null) {
            this.r = this.aa;
            this.s = this.ab;
            int var4 = this.f.a(var3[0]);
            this.b(var2, var4, this.f[var1] - 8);
            this.aa = this.r;
            this.ab = this.s;
         }

         this.ac = this.t;
      }
   }

   private void b(int var1, int var2, int var3) {
      int var4;
      if ((var4 = var2 - var3) <= 0) {
         this.r = 0;
      } else {
         var4 += 25;

         for (this.t -= var1; this.t < 0; this.t += 40) {
            if (this.s == 1) {
               this.r++;
            } else {
               this.r--;
            }

            if (this.r > var4) {
               this.r = var4;
               this.s = 0;
            } else if (this.r < -25) {
               this.r = -25;
               this.s = 1;
            }
         }
      }
   }

   private void a(Graphics var1, int var2, int var3, int var4, int var5) {
      a(var1, var2, var3, var4, var5, this.A, this.B, 3);
   }

   private void b(Graphics var1, int var2, int var3, int var4, int var5) {
      a(var1, var2, var3, var4, var5, this.y, this.z, 10);
   }

   private void c(Graphics var1, int var2, int var3, int var4, int var5) {
      int var6 = var1.getClipX();
      int var7 = var1.getClipY();
      int var8 = var1.getClipWidth();
      int var9 = var1.getClipHeight();
      var1.setClip(this.E, this.F, this.G, this.H);
      var1.setColor(0);
      var1.drawRect(var2, var3, var4 - 1, var5 - 1);
      var1.drawRect(var2 + 1, var3 + 1, var4 - 3, var5 - 3);
      var1.drawRect(var2 + 3, var3 + 3, var4 - 7, var5 - 7);
      var1.setColor(this.y);
      var1.drawRect(var2 + 2, var3 + 2, var4 - 5, var5 - 5);
      var1.setClip(var6, var7, var8, var9);
   }

   private void a(Graphics var1, int var2, int var3, int var4) {
      int var5 = this.R;
      int var6 = this.S;
      var3 += 0;
      this.a(var1, -2, var2, var3, var6, var4);
      this.b(var1, -2, var2 + var6, var3, var5, var4 + 0);
   }

   private void a(Graphics var1, int var2, int var3, int var4, int var5, int var6, int var7) {
      int var9 = this.f[var2];
      int var10 = this.g[var2];
      if (this.J == 1 && var9 > 0) {
         var10 = 0;
      }

      if (var2 == this.h && this.J == 0) {
         var1.setColor(this.b);
         var1.fillRect(var7 + this.T, var4, this.V, var6);
      }

      if (this.c[var2] == 3) {
         var6 -= this.ad;
      }

      this.a(var1, var2, var3, var4, this.g[var2], var6);
      this.b(var1, var2, var3 + var10, var4, var9, var6);
      if (this.c[var2] == 5) {
         this.d(var1, var2, var3, var4, var5, var6);
      }

      if (this.c[var2] == 4) {
         this.c(var1, var2, var3, var4, var5, var6);
      }

      if (this.c[var2] == 3) {
         int var11 = var3 + 4;
         int var12 = var4 + var6;
         int var13 = this.V - 8;
         int var14 = this.ad - 1;
         this.e(var1, var2, var11, var12, var13, var14);
      }
   }

   private void a(Graphics var1, int var2, int var3, int var4, int var5, int var6) {
      boolean var7;
      int var8;
      if (!(var7 = var2 == -2) && this.J != 1) {
         if (this.h[var2] == 0) {
            var8 = this.h == var2 ? 1 : 0;
         } else {
            var8 = 2;
         }

         if ((this.c[var2] == 5 || this.c[var2] == 4) && this.l[var2] == 0) {
            var8 = 3;
         }
      } else {
         var8 = 0;
      }

      Image var9 = null;
      if (var7) {
         var9 = this.a;
      } else if (this.a[var2] != null) {
         var9 = this.a[var2][var8];
      }

      if (var9 != null) {
         int var10 = var3 + (var5 - var9.getWidth() >> 1);
         int var11 = var4;
         if (var7 || this.J == 0) {
            var11 = var4 + (var6 - var9.getHeight() >> 1);
         } else if (this.a[var2] != null && this.a[var2].length > this.e[var2]) {
            int var12 = this.e[var2] * (this.v + 4) - 4;
            if (var9.getHeight() > var12) {
               var12 += 4;
            }

            var11 = var4 + (var12 - var9.getHeight() >> 1);
         }

         var1.drawImage(var9, var10, var11, 20);
      }

      b var13;
      if (var7) {
         var13 = this.c;
      } else {
         var13 = this.a[var2];
      }

      if (var13 != null) {
         if (var8 != var13.a) {
            var13.a(var8, -1, true);
         }

         int var14 = var3 + (var5 - var13.f() >> 1);
         int var15 = var4;
         if (var7 || this.J == 0) {
            var15 = var4 + (var6 - var13.g() >> 1);
         } else if (this.a[var2] != null && this.a[var2].length > this.e[var2]) {
            int var16 = this.e[var2] * (this.v + 4) - 4;
            if (var13.g() > var16) {
               var16 += 4;
            }

            var15 = var4 + (var16 - var13.g() >> 1);
         }

         var13.a(var1, var14 + var13.d(), var15 + var13.e());
      }
   }

   private void b(Graphics var1, int var2, int var3, int var4, int var5, int var6) {
      String[] var8;
      if (var2 == -2) {
         var8 = this.a;
      } else {
         var8 = this.a[var2];
      }

      if (var8 != null) {
         int var9 = var3 + 4;
         int var11;
         c var12;
         if (var2 == -2) {
            var11 = this.u;
            var12 = this.d;
         } else if (this.J != 0) {
            var11 = this.v;
            var12 = this.e;
         } else {
            var11 = this.w;
            var12 = this.f;
         }

         if (var2 == this.h) {
            var1.setColor(0);
         } else if (var2 == -2) {
            if (this.x == 8) {
               var1.setColor(this.c);
            } else {
               var1.setColor(0);
            }
         } else if (this.h[var2] == 0) {
            var1.setColor(this.c);
         } else if (this.h[var2] == 1) {
            var1.setColor(8355711);
         }

         if (var2 != -2 && this.J == 1) {
            int var29 = var11 + 4;
            int var28 = var4;
            int var30 = var1.getClipY();
            int var31 = var1.getClipHeight();
            int var32 = 0;
            if (var4 < var30) {
               var32 = (var30 - var4) / var29;
            }

            int var34;
            int var35 = (var34 = var30 + var31 - (var4 + var32 * var29)) == 0 ? 0 : (var34 - 1) / var29 + 1;
            int var33 = Math.min(var32 + var35, this.a[var2].length);
            int var36 = 0;
            int var37 = 0;
            if (this.J == 1) {
               var36 = this.g[var2];
               var37 = this.e[var2];
            }

            for (int var38 = var32; var38 < var33; var38++) {
               String var39 = this.a[var2][var38];
               int var40 = var9;
               int var42 = var28 + var29 * var38;
               if (var38 < var37) {
                  var40 = var9 + var36;
               } else if ((this.X & 1) != 0) {
                  int var27 = var12.a(var39);
                  var40 = var9 + ((var5 - var27 >> 1) - 4);
               }

               var12.a(var1, var39, var40, var42, 20);
            }
         } else {
            int var10 = var4 + (var6 - var11 >> 1);
            int var13;
            boolean var14 = (var13 = var12.a(var8[0])) <= var5 - 8;
            int var15 = var1.getClipX();
            int var16 = var1.getClipY();
            int var17 = var1.getClipWidth();
            int var18 = var1.getClipHeight();
            if (!var14) {
               int var19 = var15 + var17;
               int var20 = var16 + var18;
               int var21 = Math.max(var15, var9);
               int var22 = Math.max(var16, var4);
               int var23 = Math.max(var21, Math.min(var19, var9 + (var5 - 8)));
               int var24 = Math.max(var22, Math.min(var20, var4 + var6));
               var1.setClip(var21, var22, var23 - var21, var24 - var22);
               if (var2 == -2) {
                  if (this.M >= 0) {
                     int var25 = var13 - (this.R - 8);
                     var9 -= Math.min(var25, this.M);
                  }
               } else if (var2 == this.h && this.aa >= 0) {
                  int var41 = var13 - (this.f[var2] - 8);
                  var9 -= Math.min(var41, this.aa);
               }
            }

            var12.a(var1, var8[0], var9, var10, 20);
            var1.setClip(var15, var16, var17, var18);
         }
      }
   }

   private void c(Graphics var1, int var2, int var3, int var4, int var5, int var6) {
      int var8 = this.j[var2];
      int var9 = this.k[var2];
      int var10 = var3 + var5 - var8 - var9;
      int var11 = this.m[var2] - 1;
      int var12 = this.l[var2];

      for (int var13 = 1; var13 <= var11; var13++) {
         int var14 = var10 + (var13 - 1) * 7 + 4;
         int var15 = var4 + (var6 + this.w >> 1);
         int var16 = this.w / var11 * var13;
         if (var12 >= var13) {
            var1.setColor(16736550);
         } else {
            var1.setColor(5059328);
         }

         var1.fillRect(var14, var15 - var16, 6, var16);
      }
   }

   private void d(Graphics var1, int var2, int var3, int var4, int var5, int var6) {
      int var8 = this.j[var2];
      int var9 = this.k[var2];
      int var10 = var3 + var5 - var8 - var9;
      int var11 = this.l[var2];
      Image var12;
      if (this.b[var2] != null && (var12 = this.b[var2][var11]) != null) {
         var1.drawImage(var12, var10 + (var9 >> 1), var4 + (var6 >> 1), 3);
      }

      if (this.b[var2] != null) {
         b var15 = this.b[var2];
         if (var11 != var15.a) {
            var15.a(var11, -1, true);
         }

         var15.a(var1, var10 + var15.d() + (var9 - var15.f() >> 1), var4 + var15.e() + (var6 - var15.g() >> 1));
      }

      String var16;
      if (this.b[var2] != null && (var16 = this.b[var2][var11]) != null) {
         int var13 = var10 + var9 + 4;
         int var14 = var4 + (var6 - this.w >> 1);
         this.f.a(var1, var16, var13, var14, 20);
      }
   }

   private void e(Graphics var1, int var2, int var3, int var4, int var5, int var6) {
      int var8;
      int var9;
      int var10;
      int var11;
      if (this.h && this.h == var2) {
         var8 = 10748416;
         var9 = 16747008;
         var10 = 16777215;
         var11 = 9372160;
      } else {
         var8 = 16777215;
         var9 = 3355443;
         var10 = 11711154;
         var11 = 4325632;
      }

      var1.setColor(var8);
      var1.drawRect(var3, var4, var5 - 1, var6 - 1);
      var1.setColor(var9);
      var1.drawRect(var3 + 1, var4 + 1, var5 - 3, var6 - 3);
      var1.setColor(var10);
      var1.fillRect(var3 + 2, var4 + 2, var5 - 4, var6 - 4);
      var1.setColor(var11);
      boolean var12 = this.ai % 1000 > 500;
      int var13 = var3 + 4;
      int var14 = var4 + 3;
      int var15;
      var15 = (var15 = var5 - 8) - this.e.a();
      int var16;
      if ((var16 = this.a[var2].length()) == 0) {
         this.a[0] = 0;
      } else {
         this.a[var2].getChars(0, var16, this.a, 0);
      }

      int var17 = 0;
      int var18 = 0;
      if (this.n[var2] == 3) {
         boolean var19 = false;
         var17 = 0 + this.e.a('+');
      }

      for (int var29 = 0; var29 < var16; var29++) {
         var17 += this.e.a(this.a[var29]);
         if (var29 == this.ae - 1) {
            var18 = var17;
         }
      }

      if (this.h && var2 == this.h) {
         var17 += this.e.a('_');
      }

      boolean var30 = var17 <= var15;
      int var20 = var1.getClipX();
      int var21 = var1.getClipY();
      int var22 = var1.getClipWidth();
      int var23 = var1.getClipHeight();
      if (!var30) {
         int var24 = var20 + var22;
         int var25;
         int var26 = Math.max(var25 = Math.max(var20, var13), Math.min(var24, var13 + var15));
         var1.setClip(var25, var21, var26 - var25, var23);
         if (this.h && var2 == this.h) {
            int var27 = Math.max(Math.min(var18 + (var15 >> 1) - var15, var17 - var15), 0);
            var13 -= var27;
         }
      }

      if (this.n[var2] == 3) {
         this.e.a(var1, '+', var13, var14, 20);
         var13 += this.e.a('+');
      }

      int var31 = var13;

      for (int var33 = 0; var33 < var16; var33++) {
         this.e.a(var1, this.a[var33], var31, var14, 20);
         var31 += this.e.a(this.a[var33]);
      }

      if (this.h && var2 == this.h && var12 && this.af <= 0 && this.ae < this.a[var2].capacity()) {
         for (int var32 = 0; var32 < this.ae; var32++) {
            var13 += this.e.a(this.a[var32]);
         }

         this.e.a(var1, '_', var13, var14, 20);
      }

      var1.setClip(var20, var21, var22, var23);
   }

   private void d() {
      f.b();
      int var1 = -1;
      if (this.c != null && this.h < this.c.length && this.h != -1) {
         var1 = this.c[this.h];
      }

      if (var1 == 3) {
         f.b(3, 0);
      } else {
         int var2 = 0;
         if (this.h != null && this.h < this.h.length && this.h != -1) {
            var2 = this.h[this.h];
         }

         if (this.b[0] != -1 && var2 != 1) {
            f.b(this.b[0], 0);
         }
      }

      if (this.b[1] != -1) {
         f.b(this.b[1], 0);
      }

      if (this.J == 1) {
         this.k = 0;
      }

      this.ac = 0;
   }

   private int b(int var1) {
      if (this.K == 0) {
         return -1;
      } else {
         int var2 = this.K;

         do {
            var1 = (var1 + 1) % this.K;
            if (var2-- <= 0) {
               return -1;
            }
         } while (!this.a(var1));

         return var1;
      }
   }

   private int c(int var1) {
      if (this.K == 0) {
         return -1;
      } else {
         if (var1 == -1) {
            var1 = 0;
         }

         int var2 = this.K;

         do {
            var1 = (var1 + this.K - 1) % this.K;
            if (var2-- <= 0) {
               return -1;
            }
         } while (!this.a(var1));

         return var1;
      }
   }

   private void a(boolean var1) {
      if (var1) {
         this.h = true;
         f.b();
         f.b(1, 0);
         f.b(8, 0);
         this.ae = this.a[this.h].length();
      } else {
         this.h = false;
         this.c(this.h);
         this.d();
      }
   }

   private boolean a(int var1) {
      return this.c[var1] == 0 || this.c[var1] == 3 || this.c[var1] == 4 || this.c[var1] == 5 || this.c[var1] == 7;
   }

   private static String[] a(String var0, int var1, int var2, int var3, boolean var4) {
      char[] var5 = new char[]{'.', '/'};
      if (var4) {
         var1 -= g.a();
      }

      int var6 = 0;
      int var8 = 0;
      int var9 = var0.length();
      Vector var10 = new Vector();
      int var11 = 0;
      if (var0.length() == 0) {
         var10.addElement(var0);
      }

      while (var8 < var9) {
         if ((var8 = var0.indexOf("\\n", var6)) == -1) {
            var8 = var9;
         }

         boolean var12 = false;

         while (!var12) {
            int var7 = var6;
            int var13 = 0;
            int var14 = -1;
            int var15 = var1;
            if (var11 < var3) {
               var15 = var1 - var2;
            }

            while (var13 < var15 && var7 < var8) {
               char var16 = var0.charAt(var7);
               if (var4) {
                  var13 += g.a(var16);
               } else {
                  var13 += a.charWidth(var16);
               }

               var7++;
               if (var16 == ' ') {
                  var14 = var7;
               }
            }

            if (var7 == var8 && var13 <= var15) {
               var12 = true;
            } else if (var14 != -1) {
               var7 = var14 - 1;
            } else {
               var7--;
               boolean var22 = false;

               for (int var17 = var7; var17 > var6 && !var22; var17--) {
                  char var18 = var0.charAt(var17);
                  int var19 = var5.length;

                  while (--var19 >= 0 && !var22) {
                     if (var18 == var5[var19]) {
                        var7 = var17 + 1;
                        var22 = true;
                     }
                  }
               }
            }

            var10.addElement(var0.substring(var6, var7));
            var11++;
            if (var12 && var7 < var9) {
               var7 += 2;
            } else if (var14 != -1) {
               var7++;
            }

            var6 = var7;
         }
      }

      String[] var20 = new String[var10.size()];

      for (int var21 = 0; var21 < var20.length; var21++) {
         var20[var21] = (String)var10.elementAt(var21);
      }

      if (var4) {
         g = null;
      } else {
         a = null;
      }

      return var20;
   }
}
