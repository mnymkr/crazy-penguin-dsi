import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import javax.microedition.io.Connector;
import javax.microedition.io.HttpConnection;
import javax.microedition.lcdui.Command;
import javax.microedition.lcdui.CommandListener;
import javax.microedition.lcdui.Displayable;
import javax.microedition.lcdui.Graphics;

public final class j implements Runnable, CommandListener {
   private static String[][] a;
   private static boolean a;
   private static int[][][] a;
   private static int[] a;
   private static String[] a;
   private static Thread a;
   private static boolean b;
   private static String[][][] a;
   private static int[][] a;
   private boolean c = false;
   private static String a;
   private boolean d;
   private l a;
   private l[] a;
   private int[] b;
   private boolean e;
   private static final String[] b = new String[]{
      "", "createAccount", "login", "reportStats", "getLeaderBoard", "createValidatedAccount", "findAccountByPhoneNumber"
   };

   public j() {
      a = new int[24];
      a = new String[15];
      a[18] = -7;
      String[][] var1 = e.a().a();
      a[0] = var1.length;
      a[1] = 1;
      a = new int[a[0]][6][a[1]];
      a = f.b(3) == null;
      if (!a) {
         a = new int[a[0] + 1][4];
         a[0] = "";
         a[11] = "";
         a[3] = "";
         a[1] = "";
         a[4] = "";
         a[12] = "1038";
         a[13] = "yes";
         a[5] = "0";
         a[6] = f.b(2);
         a[7] = "" + System.getProperty("microedition-locale");
         a[21] = 0;
         a[22] = a[0] - 1;
      }

      a = "hs" + a[12];
      b();
   }

   public final int a(int var1, int[] var2, String var3) {
      if (var1 == -1) {
         a[8] = a[8] + var2[0];
         a();
         return 0;
      } else {
         a[13] = var1;
         a[19] = this.a(var1, var2);
         return a[19];
      }
   }

   public final boolean a(int var1) {
      this.d = var1 == 1;
      if (a) {
         if (a[0] == 1 || this.d) {
            a[18] = 1;
            return true;
         }
      } else {
         if (this.d && (a[3].equals("") || a[3] == null)) {
            a[18] = 5;
            return true;
         }

         if (this.d) {
            a[18] = 12;
            a[11] = f.a(180);
            a[9] = 3;
            this.e = true;
            return true;
         }
      }

      a[18] = 0;
      return true;
   }

   public final int a(int var1) {
      e.b();
      int var2 = 0;
      if (this.a == null) {
         if (a) {
            this.d();
         } else {
            this.c();
         }
      }

      if (this.e) {
         a = new Thread(this);
         a.start();
         this.e = false;
      }

      if (this.a == this.a[a[18]] && !this.c) {
         int[] var8;
         if ((var8 = this.a.a(var1)) != null) {
            if (a) {
               var2 = this.b(var8);
            } else {
               var2 = this.a(var8);
            }
         }
      } else {
         label103: {
            this.a = this.a[a[18]];
            this.c = false;
            if (a) {
               if (a[18] != 1) {
                  break label103;
               }

               if (!this.d && a[0] > 1) {
                  this.b[1] = 0;
               } else {
                  this.b[1] = -7;
               }

               this.a.a(a[a[13]][0], null, 1);
               String var3 = "";

               for (int var4 = 1; var4 <= 5; var4++) {
                  var3 = var3 + a(a[13], var4);
                  if (var4 < 5) {
                     var3 = var3 + "\\n";
                  }
               }

               this.a.a(0, 1, var3, null, -1);
            } else {
               if (a[18] == 0 && this.d) {
                  this.b[0] = -7;
                  if (!a[3].equals("")) {
                     this.a[0].a(2, 0, f.a(157) + " (" + a[1] + ")", null, 3);
                  } else {
                     this.a[0].b(2);
                  }

                  this.a[0].b(f.e(), f.a());
                  break label103;
               }

               if (a[18] == 0) {
                  if (!a[3].equals("")) {
                     this.a[0].a(2, 0, f.a(157) + " (" + a[1] + ")", null, 3);
                  } else {
                     this.a[0].b(2);
                  }

                  this.a[0].b(f.e(), f.a());
                  break label103;
               }

               if (a[18] == 14) {
                  this.a.a(a[a[13]][0], null, 1);
                  String var5 = b();
                  this.a.a(0, 1, var5, null, -1);
               } else if (a[18] == 15) {
                  this.a.a(a[a[13]][0], null, 1);
                  String var6 = b();
                  this.a.a(0, 1, var6, null, -1);
               } else if (a[18] == 12) {
                  this.a.a(0, 1, a[11], null, -1);
               } else if (a[18] == 16) {
                  this.a.a(f.a(174), null, 1);
                  this.a.a(0, 1, a[11], null, -1);
               } else if (a[18] == 13) {
                  this.a[13].a(0, 1, f.a(f.a(170), new String[]{a[1]}), null, -1);
               } else {
                  if (a[18] == 11) {
                     int var7 = this.a[11].a();
                     this.a[11].a(0, 0, a[1], f.a(165), null, 12, -1);
                     this.a[11].a(1, 3, "", f.a(167), null, 4, -1);
                     this.a.b(f.e(), f.a());
                     this.a[11].c(var7);
                     break label103;
                  }

                  if (a[18] != 3 && a[18] != 4 && a[18] != 5 && a[18] != 7 && a[18] != 9 && a[18] != 10) {
                     break label103;
                  }
               }
            }

            this.a.b(f.e(), f.a());
         }

         this.a.a();
      }

      return var2;
   }

   public final void a(Graphics var1) {
      if (this.a != null) {
         this.a.a(var1, 0, 0);
      }
   }

   public final void a(int var1, int var2) {
      if (this.a != null) {
         boolean var3 = false;
         if (var2 == 0 && f.a(var1) == 53) {
            if (a[18] == 15) {
               a[13] = (a[13] + 1) % (a[0] + 2);
               this.c = true;
               var3 = true;
            } else if (a[18] == 14) {
               a[13] = (a[13] + 1) % a[0];
               this.c = true;
               var3 = true;
            }
         }

         if (!var3) {
            this.a.c(var1, var2);
         }
      }
   }

   public final void commandAction(Command var1, Displayable var2) {
   }

   private int a(int var1, int[] var2) {
      int var3 = 6;
      int[] var4 = new int[1];

      for (int var5 = 0; var5 < var2.length; var5++) {
         var4[var5] = var2[var5];
      }

      if (var4[0] <= a[var1][4][0]) {
         return -1;
      } else {
         for (int var6 = 4; var6 >= 0; var6--) {
            if (var4[0] > a[var1][var6][0]) {
               a[var1][var6 + 1] = a[var1][var6];
               var3--;
               if (var6 == 0) {
                  a[var1][var6] = var4;
                  break;
               }
            }

            if (var4[0] <= a[var1][var6][0]) {
               a[var1][var6 + 1] = var4;
               break;
            }
         }

         a();
         return var3;
      }
   }

   private static String a(int var0, int var1) {
      String var2 = var1 + ". ";

      for (int var3 = 0; var3 < 1; var3++) {
         var2 = var2 + e.a().a(a[a[13]][var1 - 1][0]);
         if (var1 != 0) {
            var2 = var2 + " ";
         }
      }

      return var2;
   }

   private static void a() {
      try {
         ByteArrayOutputStream var0 = new ByteArrayOutputStream();
         DataOutputStream var1 = new DataOutputStream(var0);
         if (a) {
            for (int var2 = 0; var2 < a[0]; var2++) {
               for (int var3 = 0; var3 < 5; var3++) {
                  for (int var4 = 0; var4 < a[1]; var4++) {
                     var1.writeInt(a[var2][var3][var4]);
                  }
               }
            }
         } else {
            var1.writeInt(a[6]);
            var1.writeInt(a[7]);
            var1.writeInt(a[8]);
            var1.writeUTF(a[1]);
            var1.writeUTF(a[3]);

            for (int var6 = 0; var6 < a[0]; var6++) {
               for (int var7 = 0; var7 < 5; var7++) {
                  for (int var8 = 0; var8 < a[1]; var8++) {
                     var1.writeInt(a[var6][var7][var8]);
                  }
               }
            }
         }

         f.a(a, var0.toByteArray());
         var1.close();
         var0.close();
      } catch (Exception var5) {
      }
   }

   private static void b() {
      try {
         byte[] var0 = f.a(a);
         ByteArrayInputStream var1 = new ByteArrayInputStream(var0);
         DataInputStream var2 = new DataInputStream(var1);
         if (a) {
            for (int var3 = 0; var3 < a[0]; var3++) {
               for (int var4 = 0; var4 < 5; var4++) {
                  for (int var5 = 0; var5 < a[1]; var5++) {
                     a[var3][var4][var5] = var2.readInt();
                  }
               }
            }
         } else {
            a[6] = var2.readInt();
            a[7] = var2.readInt();
            a[8] = var2.readInt();
            a[1] = var2.readUTF();
            a[3] = var2.readUTF();

            for (int var7 = 0; var7 < a[0]; var7++) {
               for (int var8 = 0; var8 < 5; var8++) {
                  for (int var9 = 0; var9 < a[1]; var9++) {
                     a[var7][var8][var9] = var2.readInt();
                  }
               }
            }
         }

         var2.close();
         var1.close();
      } catch (Exception var6) {
      }
   }

   private void c() {
      String[][] var1 = e.a().a();
      a = new String[a[0] + 2][1];

      for (int var2 = a[0] - 1; var2 >= 0; var2--) {
         a[var2] = var1[var2];
      }

      a[a[0]] = new String[]{f.a(186), f.a(185)};
      a[a[0] + 1] = new String[]{f.a(177), ""};
      this.a = new l[17];
      this.b = new int[17];

      for (int var4 = 16; var4 >= 0; var4--) {
         this.a[var4] = e.a().a();
      }

      this.a[0].a(0, 4, 0);
      this.a[0].a(f.a(154), null, 1);
      if (a[0] > 1) {
         this.a[0].a(0, 0, f.a(155), null, 1);
      } else {
         this.a[0].a(0, 0, f.a(155), null, 14);
      }

      this.a[0].a(1, 0, f.a(156), null, 5);
      this.a[0].a(3, 0, f.a(159), null, 4);
      this.a[0].a(0, 0);
      this.a[0].a(5, 1);
      this.b[0] = -7;
      if (a[0] > 1) {
         this.a[1].a(0, a[0], 0);
         this.a[1].a(f.a(155), null, 1);

         for (int var5 = 0; var5 < a[0]; var5++) {
            this.a[1].a(var5, 0, a[var5][0], null, var5);
         }

         this.a[1].a(0, 0);
         this.a[1].a(5, 1);
         this.b[1] = 0;
      }

      this.a[2].a(0, a[0] + 2, 0);
      this.a[2].a(f.a(154), null, 1);

      for (int var6 = 0; var6 < a[0] + 2; var6++) {
         this.a[2].a(var6, 0, a[var6][0], null, var6);
      }

      this.a[2].a(0, 0);
      this.a[2].a(5, 1);
      this.b[2] = 0;
      this.a[3].a(1, 1, 0);
      this.a[3].a(f.a(157), null, 1);
      this.a[3].a(0, 1, f.a(158), null, -1);
      this.a[3].a(2, 0);
      this.a[3].a(7, 1);
      this.b[3] = 0;
      this.a[4].a(1, 1, 0);
      this.a[4].a(f.a(159), null, 1);
      this.a[4].a(0, 1, f.a(160), null, -1);
      this.a[4].a(5, 1);
      this.b[4] = 0;
      this.a[5].a(1, 1, 0);
      this.a[5].a(f.a(161), null, 1);
      this.a[5].a(0, 1, f.a(162), null, -1);
      this.a[5].a(1, 0);
      this.a[5].a(5, 1);
      this.b[5] = 0;
      this.a[6].a(0, 2, 0);
      this.a[6].a(f.a(154), null, 1);
      this.a[6].a(0, 0, f.a(164), null, 7);
      this.a[6].a(1, 0, f.a(171), null, 10);
      this.a[6].a(0, 0);
      this.a[6].a(5, 1);
      this.b[6] = 0;
      this.a[7].a(1, 1, 0);
      this.a[7].a(f.a(164), null, 1);
      this.a[7].a(0, 1, f.a(163), null, -1);
      this.a[7].a(1, 0);
      this.a[7].a(5, 1);
      this.b[7] = 8;
      this.a[8].a(0, 3, 0);
      this.a[8].a(f.a(164), null, 1);
      this.a[8].a(0, 0, "", f.a(165), null, 12, -1);
      String var7;
      if ((var7 = f.b(8)) == null || var7.equals("")) {
         var7 = "";
      }

      this.a[8].a(1, 2, var7, f.a(166), null, 20, -1);
      this.a[8].a(2, 0, f.a(164), null, 9);
      this.a[8].a(1, 0);
      this.a[8].a(5, 1);
      this.b[8] = 6;
      this.a[9].a(1, 1, 0);
      this.a[9].a(f.a(176), null, 1);
      this.a[9].a(0, 1, f.a(168), null, -1);
      this.a[9].a(11, 1);
      this.b[9] = 13;
      this.a[10].a(1, 1, 0);
      this.a[10].a(f.a(171), null, 1);
      this.a[10].a(0, 1, f.a(172), null, -1);
      this.a[10].a(1, 0);
      this.a[10].a(5, 1);
      this.b[10] = 11;
      this.a[11].a(0, 3, 0);
      this.a[11].a(f.a(171), null, 1);
      this.a[11].a(0, 0, "", f.a(165), null, 12, -1);
      this.a[11].a(1, 3, "", f.a(167), null, 4, -1);
      this.a[11].a(2, 0, f.a(171), null, 12);
      this.a[11].a(1, 0);
      this.a[11].a(5, 1);
      this.b[11] = 6;
      this.a[12].a(1, 1, 0);
      this.a[12].a(f.a(176), null, 1);
      this.a[12].a(0, 1, f.a(173), null, -1);
      this.a[12].a(11, 1);
      this.b[12] = 2;
      this.a[13].a(1, 1, 0);
      this.a[13].a(f.a(169), null, 1);
      this.a[13].a(1, 0);
      this.b[13] = 0;
      this.a[14].a(1, 1, 0);
      if (a[0] > 1) {
         this.a[14].a(12, 0);
      }

      this.a[14].a(5, 1);
      if (a[0] > 1) {
         this.b[14] = 1;
      } else {
         this.b[14] = 0;
      }

      this.a[15].a(1, 1, 0);
      this.a[15].a(12, 0);
      this.a[15].a(5, 1);
      this.b[15] = 2;
      this.a[16].a(1, 1, 0);
      this.a[16].a(5, 1);
      this.b[16] = 0;

      for (int var3 = 16; var3 >= 0; var3--) {
         if (var3 != 1 || a[0] > 1) {
            this.a[var3].b(f.e(), f.a());
         }
      }
   }

   private int a(int[] var1) {
      byte var2 = 0;
      if (var1[0] == 0) {
         if (var1[1] == 1) {
            if (a[18] == 5) {
               a[18] = 6;
            } else if (a[18] == 10 || a[18] == 7 || a[18] == 13) {
               a[18] = this.b[a[18]];
               if (a[18] == 12) {
                  a[11] = f.a(180);
                  a[9] = 2;
                  this.e = true;
               }
            }
         } else if (var1[1] == 5) {
            if (a[18] != 10 && a[18] != 7) {
               a[18] = this.b[a[18]];
               if (a[18] == -7) {
                  var2 = 1;
                  this.a = null;
                  this.a = null;
               }
            } else {
               a[18] = 6;
            }
         } else if (var1[1] == 2) {
            if (a[18] == 3) {
               a[18] = 0;
               a[3] = "";
               a[6] = 0;
               a();
            }
         } else if (var1[1] == 7) {
            if (a[18] == 3) {
               a[18] = 0;
            }
         } else if (var1[1] == 11) {
            if (a[18] == 12 || a[18] == 9) {
               b = true;
               a[18] = 0;
            }
         } else if (var1[1] == 12) {
            if (a[18] == 15) {
               a[13] = (a[13] + 1) % (a[0] + 2);
               this.c = true;
            } else if (a[18] == 14) {
               a[13] = (a[13] + 1) % a[0];
               this.c = true;
            }
         }
      } else if (var1[0] == 1) {
         if (a[18] == 11) {
            if (var1[1] == 12) {
               a[1] = this.a[11].a(0);
               a[4] = this.a[11].a(1);
               a[18] = 12;
               a[11] = f.a(180);
               a[9] = 2;
               this.e = true;
            }
         } else if (a[18] == 8) {
            if (var1[1] == 9) {
               a[1] = this.a[8].a(0);
               a[2] = this.a[8].a(1);
               a[18] = 9;
               a[11] = f.a(180);
               a[9] = 1;
               this.e = true;
            }
         } else if (a[18] == 0) {
            a[13] = 0;
            if (var1[1] == 5 && !a[3].equals("")) {
               a[18] = 12;
               a[11] = f.a(180);
               a[9] = 3;
               this.e = true;
            } else {
               a[18] = var1[1];
            }
         } else if (a[18] == 1) {
            a[13] = var1[1];
            a[18] = 14;
         } else if (a[18] == 2) {
            a[13] = var1[1];
            a[18] = 15;
         } else if (a[18] == 6) {
            a[18] = var1[1];
         }
      }

      return var2;
   }

   private static String b() {
      StringBuffer var0 = new StringBuffer("");
      if (a[18] == 14) {
         for (int var1 = 0; var1 < 5; var1++) {
            var0.append(var1 + 1);
            var0.append(". ");

            for (int var2 = 0; var2 < a[1]; var2++) {
               var0.append(" ");
               var0.append(e.a().a(a[a[13]][var1][var2]));
               if (var2 < a[1] - 1) {
                  var0.append(" ");
               }
            }

            var0.append("\\n");
         }

         var0.append("\\n");
         var0.append(f.a(178));
         var0.append(": ");
         var0.append(a[8]);
      } else if (a[13] < a[0]) {
         for (int var5 = 0; var5 < a[a[13]][0]; var5++) {
            var0.append(a[a[13]][var5][0]);
            var0.append(". ");
            var0.append(a[a[13]][var5][1]);
            var0.append(": ");

            for (int var7 = 2; var7 < a[a[13]][1]; var7++) {
               try {
                  var0.append(e.a().a(Integer.parseInt(a[a[13]][var5][var7])));
               } catch (NumberFormatException var4) {
                  var0.append(a[a[13]][var5][var7]);
               }
            }

            var0.append("\\n");
         }

         var0.append("\\n");
         var0.append(f.a(f.a(179), new String[]{a[a[13]][2] == -1 ? "-" : "" + a[a[13]][2], "" + a[a[13]][3]}));
         var0.append("\\n\\n");
         var0.append(a[0]);
      } else if (a[13] == a[0]) {
         for (int var6 = 0; var6 < a[a[13]][0]; var6++) {
            var0.append(a[a[13]][var6][0]);
            var0.append(". ");
            var0.append(a[a[13]][var6][1]);
            var0.append(": ");

            for (int var8 = 2; var8 < a[a[13]][1]; var8++) {
               var0.append(a[a[13]][var6][var8]);
            }

            var0.append("\\n");
         }

         var0.append("\\n");
         var0.append(f.a(f.a(179), new String[]{a[a[13]][2] == -1 ? "-" : "" + a[a[13]][2], "" + a[a[13]][3]}));
         var0.append("\\n\\n");
         var0.append(a[0]);
      } else {
         var0.append(f.a(188));
         var0.append(": ");
         var0.append(a[1]);
         var0.append("\\n\\n");
         var0.append(f.a(4));
         var0.append(" ");
         var0.append(f.a(185));
         var0.append(": ");
         var0.append(a[5]);
         var0.append("\\n");
         var0.append(f.a(187));
         var0.append(": ");
         var0.append(a[4]);
         var0.append("\\n\\n");
         var0.append(a[0]);
      }

      return var0.toString();
   }

   private void d() {
      a = e.a().a();
      this.a = new l[17];
      this.b = new int[17];
      if (a[0] != 1) {
         this.a[0] = e.a().a();
         this.b[0] = -7;
         this.a[0].a(0, a[0], 0);
         this.a[0].a(f.a(181), null, 1);

         for (int var1 = 0; var1 < a[0]; var1++) {
            this.a[0].a(var1, 0, a[var1][0], null, var1);
         }

         this.a[0].a(0, 0);
         this.a[0].a(5, 1);
         this.a[0].b(f.e(), f.a());
      }

      this.a[1] = e.a().a();
      this.a[1].a(1, 1, 0);
      this.a[1].a(5, 1);
   }

   private int b(int[] var1) {
      byte var2 = 0;
      if (var1[0] == 0) {
         if (var1[1] == 5) {
            a[18] = this.b[a[18]];
            if (a[18] == -7) {
               var2 = 1;
               this.a = null;
               this.a = null;
            }
         }
      } else if (var1[0] == 1 && a[18] == 0) {
         a[13] = var1[1];
         a[18] = 1;
      }

      return var2;
   }

   public final void run() {
      HttpConnection var1 = null;
      DataInputStream var2 = null;
      DataOutputStream var4 = null;
      a[10] = null;
      b = false;

      while (a[9] != 0) {
         try {
            (var1 = (HttpConnection)Connector.open(f.b(4) + "services/hybrid/" + b[a[9]])).setRequestMethod("POST");
            var1.setRequestProperty("Content-Type", "application/octet-stream");
            var1.setRequestProperty("Accept-Language", f.a(143));
            ByteArrayOutputStream var5 = new ByteArrayOutputStream();
            DataOutputStream var6;
            (var6 = new DataOutputStream(var5)).writeUTF(a[12]);
            var6.writeUTF(a[6]);
            var6.writeUTF(e.a().getAppProperty("MIDlet-Version"));
            switch (a[9]) {
               case 1:
               case 5:
                  var6.writeUTF(a[1]);
                  var6.writeUTF(a[2]);
                  var6.writeUTF(f.a(143));
                  var6.writeUTF(a[7]);
                  var6.writeUTF(a[5]);
                  var6.writeUTF(a[13]);
                  break;
               case 2:
                  var6.writeUTF(a[1]);
                  var6.writeUTF(a[4]);
                  var6.writeUTF(a[5]);
                  break;
               case 3:
                  var6.writeUTF(a[3]);
                  var6.writeInt(a[6]);
                  var6.writeInt(a[7]);
                  var6.writeInt(a[8]);
                  var6.writeUTF(c());
                  break;
               case 4:
                  var6.writeUTF(a[3]);
                  var6.writeInt(5);
                  var6.writeInt(3);
                  var6.writeInt(a[21]);
                  var6.writeInt(a[22]);
               case 6:
            }

            try {
               var6.close();
            } catch (IOException var15) {
            }

            var1.setRequestProperty("Content-Length", "" + var5.toByteArray().length);
            (var4 = var1.openDataOutputStream()).write(var5.toByteArray());

            try {
               var5.close();
            } catch (IOException var14) {
            }

            try {
               var4.close();
            } catch (IOException var13) {
            }

            var2 = var1.openDataInputStream();
            synchronized (this) {
               label133: {
                  if (!b) {
                     a[12] = var2.readInt();
                     if (a[12] != 0) {
                        a[10] = var2.readUTF();
                        a[18] = 16;
                        a[11] = a[10];
                        if (a[11] == null) {
                           a[11] = f.a(175);
                        }

                        a[9] = 0;
                        break label133;
                     }

                     switch (a[9]) {
                        case 1:
                           a();
                           a[15] = 0;
                           a[18] = 13;
                           break;
                        case 2:
                        case 5:
                        case 6:
                           a[6] = 1;
                           a[3] = var2.readUTF();
                           a();
                           a[11] = a[11] + " " + f.a(182);
                           a[9] = 3;
                           break label133;
                        case 3:
                           a[7] = 0;
                           a[8] = 0;
                           a[6]++;
                           a();
                           a[11] = a[11] + " " + f.a(183);
                           a[9] = 4;
                           break label133;
                        case 4:
                           a[0] = var2.readUTF();
                           a[5] = var2.readInt();
                           a[4] = var2.readInt();
                           a[2] = var2.readInt();
                           a[3] = var2.readInt();
                           int var8 = 0;

                           for (a = new String[a[0] + 1][8][a[1] + 2]; var2.readBoolean(); var8++) {
                              a[var8][0] = var2.readInt();
                              a[var8][1] = var2.readInt();
                              a[var8][3] = var2.readInt();
                              a[var8][2] = var2.readInt();

                              for (int var9 = 0; var9 < a[var8][0]; var9++) {
                                 for (int var10 = 0; var10 < a[var8][1]; var10++) {
                                    a[var8][var9][var10] = var2.readUTF();
                                 }
                              }
                           }

                           a();
                           a[11] = a[11] + " " + f.a(184);
                           a[18] = 2;
                        default:
                           a[9] = 0;
                           break label133;
                     }
                  }

                  a[9] = 0;
               }
            }
         } catch (Exception var20) {
            synchronized (this) {
               if (!b && (a[12] == 100 || a[12] == 200)) {
                  a[3] = "";
                  a[4] = "";
                  a();
               }

               a[18] = 16;
               a[11] = a[10];
               if (a[11] == null) {
                  a[11] = f.a(175);
               }
            }

            a[9] = 0;
         }

         try {
            var2.close();
         } catch (Exception var17) {
         }

         var2 = null;

         try {
            var1.close();
         } catch (Exception var16) {
         }

         this.c = true;
      }

      a = null;
      System.gc();
   }

   private static String c() {
      boolean var0 = false;
      StringBuffer var1 = new StringBuffer("{");

      for (int var2 = 0; var2 < a[0]; var2++) {
         if (a[var2][0][0] != 0) {
            if (var0) {
               var1.append(",");
            }

            var1.append("\"T-" + var2 + "\":{\"key\":\"T-" + var2 + "-C-0\",\"order\":\"d\",\"table\":[");

            for (int var3 = 0; var3 < a[1]; var3++) {
               if (var3 > 0) {
                  var1.append(",");
               }

               var1.append("{\"T-" + var2 + "-C-" + var3 + "\":[" + a[var2][0][var3] + "]}");
            }

            var1.append("]}");
            var0 = true;
         }
      }

      var1.append("}");
      return var1.toString();
   }

   public final String a() {
      return a ? f.a(181) : f.a(154);
   }
}
