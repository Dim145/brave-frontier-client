package bfclient.mod;

import android.util.Log;
import bfclient.server.Server;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import javax.net.ssl.HttpsURLConnection;

/**
 * Time zone of the server, for cpp/time.c. The game requires getServerTime.php to return only
 * digits: the time zone therefore comes from its own route, /bf/gme/action/getServerTimeZone.php, which
 * answers "<offset in seconds east of UTC> <abbreviation>" (for example "3600 CET"). Read once
 * at launch, on a separate thread, well before the game's first time request (it follows the
 * login). Without this route (C++ server, older Go server), the game keeps its "PST" time.
 * The same response carries the X-BF-Keep-Alive header: the seconds during which the server keeps
 * an idle connection, for the "connection" module (cpp/connection.c, {@link Mod#keepAlive}).
 */
final class ServerTimeZone {

    private static final String TAG = "bfmod";
    private static final String PATH = "/bf/gme/action/getServerTimeZone.php";
    private static final Pattern PATTERN = Pattern.compile("^(-?\\d{1,5}) ([A-Za-z0-9+-]{1,15})$");

    private ServerTimeZone() {
    }

    /** timeZone: pass the time zone to the time module; keepAlive: pass the timeout to the connection module. */
    static void request(final boolean timeZone, final boolean keepAlive) {
        if (!Server.isChosen()) {
            return;
        }
        final String url = (Server.https() ? "https://" : "http://") + Server.address() + PATH;
        final String ca = Server.ca();
        Thread thread = new Thread(new Runnable() {
            public void run() {
                // Three attempts if the network is not ready at launch (DNS, Wi-Fi); a time zone
                // arriving after the first time read is ignored by cpp/time.c.
                for (int attempt = 0; attempt < 3; attempt++) {
                    if (read(url, ca, timeZone, keepAlive)) {
                        return;
                    }
                    try {
                        Thread.sleep(2000L * (attempt + 1));
                    } catch (InterruptedException interrupted) {
                        return;
                    }
                }
            }
        }, "bfmod-timezone");
        thread.setDaemon(true);
        thread.start();
    }

    /** True if the server answered (even with an HTTP error): no point retrying. */
    private static boolean read(String url, String ca, boolean timeZone, boolean keepAlive) {
        HttpURLConnection connection = null;
        try {
            connection = (HttpURLConnection) new URL(url).openConnection();
            if (ca != null && connection instanceof HttpsURLConnection) {
                ((HttpsURLConnection) connection).setSSLSocketFactory(Server.socketFactory(ca));
            }
            connection.setConnectTimeout(8000);
            connection.setReadTimeout(8000);
            connection.setInstanceFollowRedirects(false);
            int code = connection.getResponseCode();
            if (code != 200) {
                if (timeZone) {
                    Log.i(TAG, "time: no time zone from the server (HTTP " + code + "), \"PST\" time kept");
                }
                return true;
            }
            if (keepAlive) {
                String delay = connection.getHeaderField("X-BF-Keep-Alive");
                if (delay != null && delay.trim().matches("\\d{1,5}")) {
                    Mod.keepAlive(Integer.parseInt(delay.trim()));
                }
            }
            if (!timeZone) {
                return true;
            }
            byte[] buffer = new byte[64];
            int n = 0;
            InputStream stream = connection.getInputStream();
            try {
                int received;
                while (n < buffer.length && (received = stream.read(buffer, n, buffer.length - n)) > 0) {
                    n += received;
                }
            } finally {
                stream.close();
            }
            String text = new String(buffer, 0, n, StandardCharsets.US_ASCII).trim();
            Matcher m = PATTERN.matcher(text);
            if (!m.matches()) {
                Log.w(TAG, "time: unreadable server time zone, \"PST\" time kept");
                return true;
            }
            Mod.timeZone(Integer.parseInt(m.group(1)), m.group(2));
            return true;
        } catch (Exception error) {
            Log.i(TAG, "time: server time zone unavailable (" + error + ")");
            return false;
        } finally {
            if (connection != null) {
                connection.disconnect();
            }
        }
    }
}
