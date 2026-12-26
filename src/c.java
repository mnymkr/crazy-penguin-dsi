import java.io.DataInputStream;
import java.io.IOException;
import javax.microedition.lcdui.Font;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;

public final class c {
   private Image a;
   private Font a;
   private int a;
   private int b;
   private boolean a;
   private int c;
   private byte a;
   private byte b;
   private byte[] a;
   private short[] a;
   private byte[] b;
   private byte[] c;
   private byte[] d;
   private int[] a;

   public c(Image var1, DataInputStream var2, Font var3, int var4, int var5) throws IOException {
      if (var1 != null) {
         this.a = var1;
         int var6 = var2.readShort();
         this.c = var2.readByte();
         this.a = var2.readByte();
         this.b = var2.readByte();
         byte var7 = 1;

         while (var7 < var6 * 4 / 3) {
            var7 <<= 1;
         }

         this.a((int)var7);
         this.a = new byte[var6];
         this.a = new short[var6];
         this.b = new byte[var6];
         this.c = new byte[var6];
         this.d = new byte[var6];

         while (var6 > 0) {
            int var8 = var2.read();

            for (char var9 = var2.readChar(); var8-- > 0; var9++) {
               var6--;
               this.a[var6] = var2.readByte();
               this.a[var6] = var2.readShort();
               this.b[var6] = var2.readByte();
               this.c[var6] = var2.readByte();
               this.d[var6] = var2.readByte();
               this.a(var9, (short)var6);
            }
         }
      } else {
         this.a = var3;
         this.a = var4;
         this.b = var5;
         this.a = var5 != -1;
      }
   }

   private int b(char var1) {
      int var2;
      if ((var2 = this.c(var1)) == -1) {
         var2 = this.c(' ');
      }

      return var2;
   }

   public final int a(String var1) {
      if (this.a == null) {
         return this.a.stringWidth(var1) + (this.a ? 2 : 0);
      } else {
         int var2 = 0;

         for (int var3 = 0; var3 < var1.length(); var3++) {
            char var4 = var1.charAt(var3);
            int var5 = this.b(var4);
            var2 += this.b[var5] + this.c;
         }

         if (this.c < 0) {
            var2 -= this.c;
         }

         return var2;
      }
   }

   public final int a(char var1) {
      if (this.a != null) {
         int var2 = this.b(var1);
         return this.b[var2] + this.c;
      } else {
         return this.a.charWidth(var1);
      }
   }

   public final int a() {
      if (this.a != null) {
         return 0;
      } else {
         return this.a ? 2 : 0;
      }
   }

   public final int b() {
      return this.a != null ? this.a + this.b : this.a.getHeight() + (this.a ? 2 : 0);
   }

   public final void a(Graphics var1, String var2, int var3, int var4, int var5) {
      if (this.a != null) {
         if ((var5 & 1) != 0) {
            var3 -= this.a(var2) >> 1;
         } else if ((var5 & 8) != 0) {
            var3 -= this.a(var2);
         }

         if ((var5 & 16) != 0) {
            var4 += this.a;
         } else if ((var5 & 32) != 0) {
            var4 -= this.b;
         }

         if ((var5 & 2) == 0) {
            int var22 = var1.getClipX();
            int var7 = var1.getClipY();
            int var8 = var1.getClipWidth();
            int var9 = var1.getClipHeight();

            for (int var10 = 0; var10 < var2.length(); var10++) {
               char var11 = var2.charAt(var10);
               int var12 = this.b(var11);
               byte var13 = this.b[var12];
               if (var11 != ' ') {
                  byte var14 = this.d[var12];
                  byte var15 = this.c[var12];
                  int var16 = var22 + var8;
                  int var17 = var7 + var9;
                  int var18 = Math.max(var22, var3);
                  int var19 = Math.max(var7, var4 - var14);
                  int var20 = Math.max(var18, Math.min(var16, var3 + var13));
                  int var21 = Math.max(var19, Math.min(var17, var4 - var14 + var15));
                  var1.setClip(var18, var19, var20 - var18, var21 - var19);
                  var1.drawImage(this.a, var3 - (this.a[var12] & 255), var4 - this.a[var12] - var14, 20);
               }

               var3 += var13 + this.c;
            }

            var1.setClip(var22, var7, var8, var9);
         }
      } else {
         var1.setFont(this.a);
         int var6 = var1.getColor();
         if (this.a) {
            if ((var5 & 4) != 0) {
               var3++;
            } else if ((var5 & 8) != 0) {
               var3--;
            }

            if ((var5 & 16) != 0) {
               var4++;
            } else if ((var5 & 32) != 0) {
               var4--;
            }

            var1.setColor(this.b);
            var1.drawString(var2, var3, var4 - 1, var5);
            var1.drawString(var2, var3 - 1, var4, var5);
            var1.drawString(var2, var3 + 1, var4, var5);
            var1.drawString(var2, var3, var4 + 1, var5);
         }

         var1.setColor(this.a);
         var1.drawString(var2, var3, var4, var5);
         var1.setColor(var6);
      }
   }

   public final void a(Graphics var1, char var2, int var3, int var4, int var5) {
      if (this.a != null) {
         if ((var5 & 1) != 0) {
            var3 -= this.a(var2) >> 1;
         } else if ((var5 & 8) != 0) {
            var3 -= this.a(var2);
         }

         if ((var5 & 16) != 0) {
            var4 += this.a;
         } else if ((var5 & 32) != 0) {
            var4 -= this.b;
         }

         if ((var5 & 2) == 0) {
            int var20 = var1.getClipX();
            int var7 = var1.getClipY();
            int var8 = var1.getClipWidth();
            int var9 = var1.getClipHeight();
            int var10 = this.b(var2);
            byte var11 = this.b[var10];
            if (var2 != ' ') {
               byte var12 = this.d[var10];
               byte var13 = this.c[var10];
               int var14 = var20 + var8;
               int var15 = var7 + var9;
               int var16 = Math.max(var20, var3);
               int var17 = Math.max(var7, var4 - var12);
               int var18 = Math.max(var16, Math.min(var14, var3 + var11));
               int var19 = Math.max(var17, Math.min(var15, var4 - var12 + var13));
               var1.setClip(var16, var17, var18 - var16, var19 - var17);
               var1.drawImage(this.a, var3 - (this.a[var10] & 255), var4 - this.a[var10] - var12, 20);
            }

            var1.setClip(var20, var7, var8, var9);
         }
      } else {
         var1.setFont(this.a);
         int var6 = var1.getColor();
         if (this.a) {
            if ((var5 & 4) != 0) {
               var3++;
            } else if ((var5 & 8) != 0) {
               var3--;
            }

            if ((var5 & 16) != 0) {
               var4++;
            } else if ((var5 & 32) != 0) {
               var4--;
            }

            var1.setColor(this.b);
            var1.drawChar(var2, var3, var4 - 1, var5);
            var1.drawChar(var2, var3 - 1, var4, var5);
            var1.drawChar(var2, var3 + 1, var4, var5);
            var1.drawChar(var2, var3, var4 + 1, var5);
         }

         var1.setColor(this.a);
         var1.drawChar(var2, var3, var4, var5);
         var1.setColor(var6);
      }
   }

   private void a(int var1) {
      this.a = new int[var1];
   }

   private void a(char var1, short var2) {
      int var3 = d(var1);

      for (int var4 = 0; var4 < this.a.length; var4++) {
         int var5;
         if ((var5 = this.a[var3 & this.a.length - 1]) == 0) {
            this.a[var3 & this.a.length - 1] = var1 << 16 | var2 & '\uffff';
            return;
         }

         var3++;
      }
   }

   private int c(char var1) {
      int var2 = d(var1);

      int var4;
      for (int var3 = 0; var3 < this.a.length && (var4 = this.a[var2 & this.a.length - 1]) != 0; var3++) {
         if (var4 >>> 16 == var1) {
            return var4 & 65535;
         }

         var2++;
      }

      return -1;
   }

   private static int d(char var0) {
      return (var0 + 4660) * (var0 + 17185);
   }
}
