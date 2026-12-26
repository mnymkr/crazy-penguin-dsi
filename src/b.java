import com.nokia.mid.ui.DirectGraphics;
import com.nokia.mid.ui.DirectUtils;
import java.io.DataInputStream;
import java.io.IOException;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;

public final class b {
   private static boolean a = "null".equals("null");
   private short[][] a;
   public int a;
   public int b;
   public int c;
   private int k;
   public int d;
   private boolean b = true;
   private int l;
   private int m;
   private short a;
   private short b;
   public int e;
   public int f;
   public int g;
   public int h;
   public int i;
   public int j;
   private static Image[] a = new Image[0];
   private static int[] a = new int[0];
   private static int[] b = new int[0];
   private static int[] c = new int[0];
   private static int n = 0;
   private static int[][] a;
   private static Image a;
   private static int[] d;

   public b(short[][] var1, boolean var2) {
      this.a = var1;
      int var3 = var1.length;

      while (--var3 >= 0) {
         short[] var4;
         if ((var4 = var1[var3]) != null) {
            a(var4, 1);
         }
      }

      this.a(0, var2 ? -1 : 1, false);
   }

   public b(short[] var1, boolean var2) {
      this(new short[][]{var1}, var2);
   }

   public static short[] a(int var0) {
      if (var0 == -1) {
         return null;
      } else {
         int var2 = 0;
         byte[] var3;
         byte[] var10000 = var3 = f.a(var0);
         var2++;
         int var101 = var10000[0] << 8;
         var2++;
         int var4;
         boolean var5 = ((var4 = var101 | var3[1] & 255) & 16384) == 16384;
         boolean var6 = (var4 & 32768) == 32768;
         short[] var1;
         short var75;
         (var1 = new short[var75 = (short)(var4 & -49153)])[4] = 1;
         if (var5) {
            var2++;
            var1[4] = (short)var3[2];
         }

         if (var6) {
            var1[0] = (short)var3[var2++];
            var1[1] = (short)var3[var2++];
            var1[2] = (short)(var3[var2++] & 255);
            var1[3] = (short)(var3[var2++] & 255);
         } else {
            var1[0] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
            var1[1] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
            var1[2] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
            var1[3] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
         }

         short var7 = (short)(6 + (var1[4] << 1));

         for (int var9 = 0; var9 < var1[4]; var9++) {
            short var8 = var7;
            short var10 = -1;
            short var11 = 32767;
            if (var5) {
               var10 = (short)var3[var2++];
               var11 = (short)(var3[var2++] << 8 | var3[var2++] & 255);
            }

            if (var10 != -1) {
               var1[6 + (var9 << 1)] = (short)(var1[6 + (var10 << 1)] | '耀');
            } else {
               short var12 = (short)(var3[var2++] & 255);
               short var13 = (short)(var3[var2++] & 255);
               var1[var7++] = var13;

               while (--var13 >= 0) {
                  var1[var7++] = (short)(var3[var2++] & 255);
                  if (var6) {
                     var1[var7++] = (short)var3[var2++];
                     var1[var7++] = (short)var3[var2++];
                     var1[var7++] = (short)(var3[var2++] & 255);
                     var1[var7++] = (short)(var3[var2++] & 255);
                  } else {
                     var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                     var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                     var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                     var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                  }
               }

               var1[var7++] = var12;

               while (--var12 >= 0) {
                  short var14 = (short)(var3[var2] & 7);
                  var1[var7++] = var14;
                  int var15 = var3[var2] >> 6 & 3;
                  int var16 = (var3[var2++] >> 3 & 7) + 1;
                  if (var14 == 0) {
                     int var17 = var3[var2++] << 24 | var3[var2++] << 16 | var3[var2++] << 8 | var3[var2++] & 255;
                     short var18 = 0;
                     if (a) {
                        var18 = (short)(var3[var2++] & 255);
                     }

                     if (var6) {
                        var1[var7++] = (short)var3[var2++];
                        var1[var7++] = (short)var3[var2++];
                     } else {
                        var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                        var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                     }

                     var1[var7++] = a(var17, var18, var15, var16, true);
                  } else {
                     var1[var7++] = (short)(var3[var2++] & '\uffff');
                     var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                     if (var6) {
                        var1[var7++] = (short)var3[var2++];
                        var1[var7++] = (short)var3[var2++];
                        if (var14 == 5) {
                           var1[var7++] = (short)var3[var2++];
                           var1[var7++] = (short)var3[var2++];
                           var1[var7++] = (short)var3[var2++];
                           var1[var7++] = (short)var3[var2++];
                        } else if (var14 == 3) {
                           var1[var7++] = (short)var3[var2++];
                           var1[var7++] = (short)var3[var2++];
                        } else {
                           var1[var7++] = (short)(var3[var2++] & 255);
                           var1[var7++] = (short)(var3[var2++] & 255);
                        }
                     } else {
                        var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                        var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                        var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                        var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                        if (var14 == 5) {
                           var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                           var1[var7++] = (short)(var3[var2++] << 8 | var3[var2++] & 255);
                        }
                     }
                  }
               }

               var1[6 + (var9 << 1)] = var8;
            }

            var1[6 + (var9 << 1) + 1] = var11;
         }

         return var1;
      }
   }

   public static short[][] a(int[] var0) {
      short[][] var1 = new short[var0.length][];
      int var2 = var0.length;

      while (--var2 >= 0) {
         var1[var2] = a(var0[var2]);
      }

      return var1;
   }

   public final short[] a() {
      return this.a[this.a];
   }

   public final int a() {
      return this.a[this.a] == null ? -1 : this.c;
   }

   public final int b() {
      short[] var1;
      return this.a[this.a] == null ? -1 : (var1 = this.a[this.a])[6] & 32767;
   }

   public final void a(int var1) {
      if (this.a[this.a] != null) {
         for (this.d += var1; this.d >= this.k; this.b()) {
            if (this.b) {
               this.d = 0;
            } else {
               this.d = this.d - this.k;
            }
         }
      }
   }

   public final void a(Graphics var1, int var2, int var3) {
      short[] var4;
      if ((var4 = this.a[this.a]) != null) {
         var2 -= var4[0];
         var3 -= var4[1];
         var2 += this.a;
         var3 += this.b;
         int var5 = this.c + var4[this.c] * 5;
         int var6 = var4[++var5];

         while (--var6 >= 0) {
            short var7;
            if ((var7 = var4[++var5]) == 0) {
               short var8 = var4[++var5];
               short var9 = var4[++var5];
               short var10;
               int var11 = (var10 = var4[++var5]) >>> 13;
               var10 = (short)(var10 & 2047);
               Image var12 = a[var10];
               if (var11 != 0) {
                  DirectGraphics var13 = DirectUtils.getDirectGraphics(var1);
                  short var14 = 0;
                  if ((var11 & 1) != 0) {
                     var14 = 8192;
                  }

                  if ((var11 & 2) != 0) {
                     var14 |= 16384;
                  }

                  var13.drawImage(var12, var2 + var8, var3 + var9, 20, var14);
               } else {
                  var1.drawImage(var12, var2 + var8, var3 + var9, 20);
               }
            } else {
               int var36 = var4[++var5] << 16 | var4[++var5] & '\uffff';
               var1.setColor(var36);
               if (var7 == 3) {
                  var1.drawLine(var2 + var4[++var5], var3 + var4[++var5], var2 + var4[++var5], var3 + var4[++var5]);
               } else if (var7 == 2) {
                  var1.drawRect(var2 + var4[++var5], var3 + var4[++var5], var4[++var5], var4[++var5]);
               } else if (var7 == 1) {
                  var1.fillRect(var2 + var4[++var5], var3 + var4[++var5], var4[++var5], var4[++var5]);
               } else if (var7 == 4) {
                  a(var1, var2 + var4[++var5], var3 + var4[++var5], var4[++var5], var4[++var5], 1);
               } else if (var7 == 5) {
               }
            }
         }
      }
   }

   public final void a(int var1, int var2, boolean var3) {
      this.a = var1;
      short[] var4;
      if ((var4 = this.a[this.a]) != null) {
         this.l = var2;
         this.m = var2;
         this.b(0);
         this.b = var3;
      }
   }

   public final void a(int var1, boolean var2) {
      this.l = var1;
      this.m = var1;
      this.b(0);
      this.b = var2;
   }

   public final int c() {
      return this.a.length;
   }

   public final void b(int var1) {
      short[] var2;
      if ((var2 = this.a[this.a]) != null) {
         this.b = var1;
         this.c = var2[6 + (this.b << 1)] & 32767;
         this.k = var2[6 + (this.b << 1) + 1];
         this.m = this.l;
         this.d = 0;
      }
   }

   public final boolean a() {
      return this.a[this.a] == null ? true : this.m == 0;
   }

   public final int d() {
      short[] var1;
      return (var1 = this.a[this.a]) != null ? var1[0] : 0;
   }

   public final int e() {
      short[] var1;
      return (var1 = this.a[this.a]) != null ? var1[1] : 0;
   }

   public final int f() {
      short[] var1;
      return (var1 = this.a[this.a]) != null ? var1[2] : 0;
   }

   public final int g() {
      short[] var1;
      return (var1 = this.a[this.a]) != null ? var1[3] : 0;
   }

   private void b() {
      short[] var1;
      short var2 = (var1 = this.a[this.a])[4];
      if (++this.b >= var2) {
         if (this.m > 0) {
            this.m--;
         }

         if (this.m == 0) {
            this.b = var2 - 1;
         } else {
            this.b = 0;
         }
      }

      int var3 = 6 + (this.b << 1);
      this.c = var1[var3++] & 32767;
      this.k = var1[var3];
   }

   public static void a() throws IOException {
      byte[] var0;
      a = Image.createImage(var0 = a(new int[]{0, 0}, new byte[1], 1, 1, -1, 0, 0, 1), 0, var0.length);
      if (a) {
         DataInputStream var1;
         a = new int[(var1 = f.a(458784)).readInt()][];

         for (int var3 = 0; var3 < a.length; var3++) {
            byte[] var5;
            int var6 = (var5 = f.a(var1.readInt())).length / 3;
            a[var3] = new int[var6];

            for (int var7 = 0; var7 < var6; var7++) {
               a[var3][var7] = (var5[var7 * 3] & 255) << 24 | (var5[var7 * 3 + 1] & 255) << 16 | (var5[var7 * 3 + 2] & 255) << 8 | 0xFF;
            }
         }

         var1.close();
      }
   }

   public static Image a(int var0, int var1, int var2) {
      if (var0 == -1) {
         return a;
      } else {
         byte[] var3;
         int var4 = (var3 = f.a(var0))[1] << 24 | var3[2] << 16 | var3[3] << 8 | var3[4] & 255;
         int var5 = 0;
         if (a) {
            var5 = var3[5] & 255;
            return a(var4, var5, var1, var2);
         } else {
            byte[] var6;
            return Image.createImage(var6 = f.a(var4), 0, var6.length);
         }
      }
   }

   private static short a(int var0, int var1, int var2, int var3, boolean var4) {
      int var5;
      if (var4 && a) {
         var5 = 0;
      } else {
         var1 |= var2 << 13;
         var5 = var2;
      }

      var1 |= var3 - 1 << 11;
      int var6;
      if ((var6 = a(b, var0, 1)) != -1 && c[var6] == var1) {
         return var4 ? (short)(var6 | var2 << 13) : (short)var6;
      } else {
         if (n == 0) {
            Image[] var7 = new Image[a.length + 1];
            System.arraycopy(a, 0, var7, 0, a.length);
            a = var7;
            b = a(b, new int[]{var0});
            c = a(c, new int[]{var1});
            a = a(a, new int[]{0});
            var6 = b.length - 1;
         } else {
            var6 = a(b, -1, 1);
            b[var6] = var0;
            c[var6] = var1;
            n--;
         }

         if (!a) {
            byte[] var10 = f.a(var0);
            a[var6] = Image.createImage(var10, 0, var10.length);
            return (short)var6;
         } else {
            a[var6] = a(var0, var1, var5, var3);
            c[var6] = var1;
            return var4 ? (short)(var6 | var2 << 13) : (short)var6;
         }
      }
   }

   private static Image a(int var0, int var1, int var2, int var3) {
      byte[] var4;
      int var5 = (var4 = f.a(var0))[0] << 8 | var4[1] & 255;
      int var6 = var4[2] << 8 | var4[3] & 255;
      byte[] var7;
      if ((var1 & 2047) < 254) {
         var7 = a(a[var1 & 2047], var4, var5, var6, -1, 12, var2, var3);
      } else if ((var1 & 2047) == 254) {
         var7 = a(null, var4, var5, var6, 254, 4, var2, var3);
      } else {
         var7 = a(null, var4, var5, var6, 255, 4, var2, var3);
      }

      return Image.createImage(var7, 0, var7.length);
   }

   private static void a(short[] var0, int var1) {
      int var2 = var0[4];

      while (--var2 >= 0) {
         short var4;
         if ((var4 = var0[6 + (var2 << 1)]) >= 0) {
            var4 += var0[var4] * 5 + 1;
            int var5 = var0[var4++];

            while (--var5 >= 0) {
               short var3;
               if ((var3 = var0[var4]) == 0) {
                  var4 += 3;
                  int var6 = var0[var4++] & 2047;
                  a[var6] = a[var6] + var1;
               } else {
                  var4 += 7;
                  if (var3 == 5) {
                     var4 += 2;
                  }
               }
            }
         }
      }
   }

   private static int a(int[] var0, int var1, int var2) {
      if (var0 == null) {
         return -1;
      } else {
         int var3 = 0;

         while (var3 < var0.length) {
            if (var0[var3] == var1) {
               return var3;
            }

            var3 += var2;
         }

         return -1;
      }
   }

   private static int[] a(int[] var0, int[] var1) {
      int var2;
      int[] var3 = new int[(var2 = var0 == null ? 0 : var0.length) + var1.length];
      if (var0 != null) {
         System.arraycopy(var0, 0, var3, 0, var0.length);
      }

      System.arraycopy(var1, 0, var3, var2, var1.length);
      return var3;
   }

   private static void a(Graphics var0, int var1, int var2, int var3, int var4, int var5) {
      int var6 = var4 * var4;
      int var7;
      var7 = (var7 = (var4 << 8) / var3) * var7;
      int var8 = -var4;

      while (var8 <= 0) {
         int var9 = var6 - var8 * var8;

         for (int var10 = var3; var10 >= 0; var10 -= var5) {
            if (var10 * var10 * var7 >> 16 <= var9) {
               var0.fillRect(var1 - var10 - 1, var2 + var8, (var10 << 1) + 1, var5);
               var0.fillRect(var1 - var10 - 1, var2 - var8 - (var5 - 1), (var10 << 1) + 1, var5);
               break;
            }
         }

         var8 += var5;
      }
   }

   private static byte[] a(int[] var0, byte[] var1, int var2, int var3, int var4, int var5, int var6, int var7) {
      boolean var8 = (var6 & 1) > 0;
      boolean var9 = (var6 & 2) > 0;
      byte var11 = 4;
      byte var12 = 4;
      int var13 = 0;
      if (var4 == -1) {
         var11 = 1;
         var12 = 1;
         var13 = 3 * var0.length + 4 + 4 + 4 + 1 + 4 + 4 + 4;
      }

      if (var4 == 254) {
         var12 = 3;
      }

      int var14 = 65531;
      int var15 = var2;
      var3 *= var7;
      var2 *= var7;
      var14 -= var14 % (var2 * var11 + 1);
      int var16;
      int var17 = ((var16 = var2 * var3 * var11 + var3) - 1) / var14 + 1;
      int var18 = 6 + var16 + var17 * 5;
      byte[] var19;
      (var19 = new byte[37 + var13 + 4 + 4 + var18 + 4 + 8])[0] = -119;
      var19[1] = 80;
      var19[2] = 78;
      var19[3] = 71;
      var19[4] = 13;
      var19[5] = 10;
      var19[6] = 26;
      var19[7] = 10;
      var19[11] = 13;
      var19[12] = 73;
      var19[13] = 72;
      var19[14] = 68;
      var19[15] = 82;
      var19[18] = (byte)(var2 >> 8);
      var19[19] = (byte)var2;
      var19[22] = (byte)(var3 >> 8);
      var19[23] = (byte)var3;
      var19[24] = 8;
      var19[25] = (byte)(var4 == -1 ? 3 : 6);
      int var20 = a(var19, 12, 17);
      var19[29] = (byte)(var20 >> 24);
      var19[30] = (byte)(var20 >> 16);
      var19[31] = (byte)(var20 >> 8);
      var19[32] = (byte)var20;
      int var46 = 33;
      if (var4 == -1) {
         int var22 = var0.length * 3;
         var19[35] = (byte)(var22 >> 8);
         var19[36] = (byte)var22;
         var19[37] = 80;
         var19[38] = 76;
         var19[39] = 84;
         var19[40] = 69;
         var46 = 41;

         for (int var23 = 0; var23 < var0.length; var23++) {
            var19[var46++] = (byte)(var0[var23] >> 24);
            var19[var46++] = (byte)(var0[var23] >> 16);
            var19[var46++] = (byte)(var0[var23] >> 8);
         }

         var20 = a(var19, var46 - var22 - 4, var22 + 4);
         var19[var46++] = (byte)(var20 >>> 24);
         var19[var46++] = (byte)(var20 >>> 16);
         var19[var46++] = (byte)(var20 >>> 8);
         var19[var46++] = (byte)var20;
         var46 += 3;
         var19[var46++] = 1;
         var19[var46++] = 116;
         var19[var46++] = 82;
         var19[var46++] = 78;
         var19[var46++] = 83;
         var46++;
         var20 = a(var19, var46 - 5, 5);
         var19[var46++] = (byte)(var20 >>> 24);
         var19[var46++] = (byte)(var20 >>> 16);
         var19[var46++] = (byte)(var20 >>> 8);
         var19[var46++] = (byte)var20;
      }

      var19[var46++] = (byte)(var18 >> 24);
      var19[var46++] = (byte)(var18 >> 16);
      var19[var46++] = (byte)(var18 >> 8);
      var19[var46++] = (byte)var18;
      int var88 = var46;
      var19[var46++] = 73;
      var19[var46++] = 68;
      var19[var46++] = 65;
      var19[var46++] = 84;
      var19[var46++] = 120;
      var19[var46++] = 1;
      int var89 = 1;
      int var24 = var14;
      int var25 = 0;

      for (int var26 = 0; var26 < var17; var26++) {
         if (var26 == var17 - 1) {
            var19[var46++] = 1;
            var24 = var16 % var14;
         } else {
            var19[var46++] = 0;
         }

         var19[var46++] = (byte)var24;
         var19[var46++] = (byte)(var24 >> 8);
         int var27 = var24 ^ 65535;
         var19[var46++] = (byte)var27;
         var19[var46++] = (byte)(var27 >> 8);

         for (int var28 = 0; var25 < var3 && var28 < var24; var25++) {
            var28++;
            var19[var46++] = 0;
            int var30 = var9 ? var3 - var25 - var7 : var25;
            if (var7 != 1) {
               var30 /= var7;
            }

            var30 *= var15;

            for (int var31 = 0; var31 < var2; var31++) {
               int var29 = var8 ? var2 - var31 - var7 : var31;
               if (var7 != 1) {
                  var29 /= var7;
               }

               int var32 = var5 + (var30 + var29) * var12;
               var19[var46++] = var1[var32++];
               if (var4 != -1) {
                  var19[var46++] = var1[var32++];
                  var19[var46++] = var1[var32++];
                  var19[var46++] = var4 == 255 ? var1[var32] : -1;
               }

               var28 += var11;
            }
         }

         var89 = a(var19, var46 - var24, var24, var89);
      }

      var19[var46++] = (byte)(var89 >>> 24);
      var19[var46++] = (byte)(var89 >>> 16);
      var19[var46++] = (byte)(var89 >>> 8);
      var19[var46++] = (byte)var89;
      var20 = a(var19, var88, var46 - var88);
      var19[var46++] = (byte)(var20 >>> 24);
      var19[var46++] = (byte)(var20 >>> 16);
      var19[var46++] = (byte)(var20 >>> 8);
      var19[var46++] = (byte)var20;
      var46 += 4;
      var19[var46++] = 73;
      var19[var46++] = 69;
      var19[var46++] = 78;
      var19[var46++] = 68;
      var19[var46++] = -82;
      var19[var46++] = 66;
      var19[var46++] = 96;
      var19[var46] = -126;
      return var19;
   }

   private static int a(byte[] var0, int var1, int var2, int var3) {
      int var4 = var3 >>> 16;
      int var5 = var3 & 65535;
      var2 += var1;

      for (int var6 = var1; var6 < var2; var6++) {
         var5 = (var5 + (var0[var6] & 255)) % 65521;
         var4 = (var4 + var5) % 65521;
      }

      return (var4 << 16) + var5;
   }

   private static int a(byte[] var0, int var1, int var2) {
      if (d == null) {
         d = new int[256];

         for (int var4 = 0; var4 < 256; var4++) {
            int var3 = var4;

            for (int var5 = 0; var5 < 8; var5++) {
               if ((var3 & 1) != 0) {
                  var3 = -306674912 ^ var3 >>> 1;
               } else {
                  var3 >>>= 1;
               }

               d[var4] = var3;
            }
         }
      }

      int var7 = -1;

      for (int var6 = var2 + var1; var1 < var6; var1++) {
         var7 = d[(var7 ^ var0[var1]) & 0xFF] ^ var7 >>> 8;
      }

      return ~var7;
   }
}
