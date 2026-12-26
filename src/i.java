import javax.microedition.io.Connector;
import javax.microedition.lcdui.Command;
import javax.microedition.lcdui.CommandListener;
import javax.microedition.lcdui.Displayable;
import javax.microedition.lcdui.Form;
import javax.microedition.lcdui.Graphics;
import javax.microedition.lcdui.TextField;
import javax.wireless.messaging.MessageConnection;
import javax.wireless.messaging.TextMessage;

public final class i implements CommandListener, Runnable {
   private static l[] a;
   private static l a;
   private static String a;
   private static String b;
   private static String c;
   private static int a = 0;
   private static Form a;
   private static TextField a;
   private static Command a;
   private static Command b;
   private static i a;
   private static MessageConnection a;

   public static void a(String var0) {
      b = var0;
   }

   public static int a(int var0) {
      e.b();
      byte var1 = 0;
      if (a == -1) {
         b();
         return 2;
      } else {
         if (a == null) {
            a();
         }

         if (a != null && a == a[a]) {
            if (a == 2) {
               try {
                  a = a.getString();
                  if (a != null && !a.equals("")) {
                     f.a();
                     a = (MessageConnection)Connector.open("sms://" + a);
                     TextMessage var2;
                     (var2 = (TextMessage)a.newMessage("text")).setAddress("sms://" + a);
                     var2.setPayloadText(b);
                     a.send(var2);
                     a = 3;
                  } else {
                     a = 5;
                  }
               } catch (Exception var12) {
                  a = 4;
               } finally {
                  try {
                     a.close();
                     a = null;
                  } catch (Exception var11) {
                  }
               }
            } else {
               int[] var14;
               if ((var14 = a.a(var0)) != null) {
                  if (a == 0) {
                     if (var14[1] == 5) {
                        var1 = 2;
                     } else {
                        a = 1;
                     }
                  }

                  if (a == 3) {
                     var1 = 1;
                  }

                  if (a == 4) {
                     var1 = 2;
                  }

                  if (a == 5) {
                     a = 1;
                  }
               }
            }

            if (var1 != 0) {
               b();
            }

            return var1;
         } else {
            if (a == 1) {
               if (a != null) {
                  a = null;
                  f.b();
                  f.b(false);
                  a = new TextField(f.a(190), "", 15, 3);
                  a = new Form(f.a(34));
                  a.append(a);
                  a.append(b);
                  a = new Command(f.a(195), 1, 0);
                  a.addCommand(a);
                  b = new Command(f.a(55), 2, 0);
                  a.addCommand(b);
                  if (a == null) {
                     a = new i();
                  }

                  a.setCommandListener(a);
                  e.a(a);
               }
            } else {
               a = a[a];
               a.a();
            }

            return 0;
         }
      }
   }

   private static void a() {
      if (c == null) {
         c = f.a(189);
      }

      a = new l[6];

      for (int var0 = 0; var0 < 6; var0++) {
         String var1 = null;
         byte var2 = -1;
         byte var3 = -1;
         if (var0 == 0) {
            var1 = c;
            var2 = 1;
            var3 = 5;
         }

         if (var0 == 2) {
            var1 = f.a(191);
         }

         if (var0 == 3) {
            var1 = f.a(192);
            var2 = 1;
         }

         if (var0 == 4) {
            var1 = f.a(194);
            var2 = 1;
         }

         if (var0 == 5) {
            var1 = f.a(193);
            var2 = 1;
         }

         a[var0] = e.a().a();
         a[var0].a(1, 1, 0);
         a[var0].a(f.a(34), null, 1);
         a[var0].a(0, 1, var1, null, 0);
         a[var0].b(f.e(), f.a());
         if (var2 != -1) {
            a[var0].a(var2, 0);
         }

         if (var3 != -1) {
            a[var0].a(var3, 1);
         }
      }
   }

   public static void a(Graphics var0) {
      if (a != null) {
         a.a(var0, 0, 0);
      }
   }

   public static void a(int var0, int var1) {
      if (a != null) {
         a.c(var0, var1);
      }
   }

   private static void b() {
      f.b();
      a = 0;
      a = null;
      a = null;
      b = null;
      c = null;
      a = null;
      b = null;
      a = null;
      a = null;
      a = null;
   }

   public final void commandAction(Command var1, Displayable var2) {
      if (a == 1) {
         if (var1 == a) {
            a = 2;
         } else {
            a = -1;
         }

         f.b(true);
      }
   }

   public final void run() {
   }
}
