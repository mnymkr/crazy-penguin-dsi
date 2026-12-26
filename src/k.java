import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.Image;

public final class k implements Runnable {
   private static l a;
   private static l[] a;
   private static String a;
   private static int b = 0;
   private static int c = 0;
   public static int a = 0;
   private static String[] a = null;
   private static String[] b = null;
   private static l b = null;
   private static l c = null;
   private static Image a = null;
   private static Image b = null;

   public static int a(int var0) {
      e.b();
      byte var1 = 0;
      a += var0;
      if (a.length == 0) {
         return 2;
      } else {
         l var2 = null;
         if (b >= 0) {
            var2 = a[b];
         } else if (b == -1) {
            var2 = b;
         } else if (b == -2) {
            var2 = c;
         }

         if (a != null && a == var2) {
            int[] var3;
            if ((var3 = a.a(var0)) != null) {
               if (b < 0) {
                  if (b == -2) {
                     b = c;
                  } else {
                     var1 = 2;
                  }
               } else if (var3[1] == 5) {
                  var1 = 2;
               } else {
                  a = a[b];
                  if (a == null) {
                     c = b;
                     b = -2;
                  } else if (e.a(a)) {
                     var1 = 1;
                  } else {
                     b = -1;
                  }
               }
            }
         } else {
            a = var2;
            a.a();
         }

         if (var1 != 0) {
            b = 0;
            f.b();
            a = null;
            a = null;
         }

         return var1;
      }
   }

   public static void a(Graphics var0) {
      if (b < 0) {
         if (b == -1) {
            b.a(var0, 0, 0);
         }

         if (b == -2) {
            c.a(var0, 0, 0);
         }
      } else {
         if (a != null) {
            a.a(var0, b.getWidth() + 5, 0);
            if (b != -1 && a.length > 1) {
               int var1 = a / 40 % 5;
               var0.drawImage(a, 5 - var1, f.a() / 2, 6);
               var0.drawImage(b, f.e() - 5 + var1, f.a() / 2, 10);
            }
         }
      }
   }

   public static void a(int var0, int var1) {
      if (a != null) {
         if (a != null) {
            int var2 = 0;
            if (var1 == 0) {
               var2 = f.a(var0);
            }

            if (b >= 0) {
               if (var2 == 52) {
                  b--;
                  if (b < 0) {
                     b = a.length - 1;
                  }
               } else if (var2 == 54) {
                  b++;
                  if (b > a.length - 1) {
                     b = 0;
                  }
               }
            }
         }

         a.c(var0, var1);
      }
   }

   public final void run() {
      if (!e.a(a)) {
         b = -1;
      }
   }

   private static String[] a() {
      String var0;
      if ((var0 = f.b(5)) == null) {
         return new String[]{"none"};
      } else {
         int var1 = 0;
         int var2 = 0;
         int var3 = 0;

         while (var3 < var0.length()) {
            var2++;
            if (!var0.startsWith("none!.!", var3) && !var0.substring(var3).equals("none")) {
               var1++;
               int var4;
               if ((var4 = var0.indexOf("!.!", var3)) == -1) {
                  break;
               }

               var3 = var4 + "!.!".length();
            } else {
               var3 += "none".length() + "!.!".length();
            }
         }

         if (var1 == 0) {
            return new String[0];
         } else {
            b = new String[var2];
            var3 = 0;

            for (int var7 = 0; var7 < var2; var7++) {
               int var5;
               if ((var5 = var0.indexOf("!.!", var3)) == -1) {
                  var5 = var0.length();
               }

               if (var3 < var5) {
                  b[var7] = var0.substring(var3, var5);
               } else {
                  b[var7] = "nolink";
               }

               var3 = var5 + "!.!".length();
            }

            a = new String[var1];
            int var8 = 0;

            for (int var9 = 0; var9 < var2; var9++) {
               if (!"none".equals(b[var9])) {
                  if ("nolink".equals(b[var9])) {
                     a[var8] = null;
                  } else {
                     a[var8] = b[var9] + "&aid=" + "1038" + "&clk=0&car=" + f.b(2) + "&lng=" + f.a(143);
                  }

                  var8++;
               }
            }

            return a;
         }
      }
   }

   public static void a(String[] var0, Image[] var1, String[] var2, Image[] var3) {
      a = f.a(131073);
      b = f.a(131074);
      f.a(24, 144, null, 0);
      int var4 = a.getWidth() + b.getWidth() + 10;
      a = new l[a().length];
      int var6 = 0;

      for (int var7 = 0; var7 < b.length; var7++) {
         byte var8 = 0;
         if (!"none".equals(b[var7])) {
            Image var9 = null;
            if (var1 != null && var1[var7] != null) {
               var9 = var1[var7];
            }

            String var10 = null;
            if (var0 != null && var0[var7] != null) {
               var10 = var0[var7];
            }

            Image var11 = null;
            if (var3 != null && var3[var7] != null) {
               var11 = var3[var7];
               var8 = 1;
            }

            String var12 = null;
            if (var2 != null && var2[var7] != null) {
               var12 = var2[var7];
            }

            l var13;
            (var13 = e.a().a()).a(1, 2, var8);
            var13.a(var10, var9, 1);
            if (var11 != null) {
               var13.a(0, 1, null, new Image[]{var11}, 0);
               var13.a(1, 1, var12, null, 0);
            } else {
               var13.a(0, 1, var12, null, 0);
            }

            var13.a(24, 0);
            var13.a(5, 1);
            var13.b(f.e() - var4, f.a());
            a[var6] = var13;
            var6++;
         }
      }

      c = e.a().a();
      c.a(1, 1, 0);
      c.a(f.a(33), null, 1);
      c.a(0, 1, f.a(35), null, 0);
      c.a(1, 0);
      c.b(f.e(), f.a());
      b = e.a().a();
      b.a(1, 1, 0);
      b.a(f.a(33), null, 1);
      b.a(0, 1, f.a(142), null, 0);
      b.a(1, 0);
      b.b(f.e(), f.a());
   }
}
