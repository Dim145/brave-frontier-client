package sg.gumi.bravefrontier;

import com.pusher.client.AuthorizationFailureException;
import com.pusher.client.Authorizer;
import com.pusher.client.util.ConnectionFactory;
import java.io.ByteArrayOutputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.net.URL;
import javax.net.ssl.HttpsURLConnection;
import javax.net.ssl.SSLSocketFactory;

/**
 * The guild raids' channel authentication (pres-auth.php) over HTTPS with the player's CA. It sends
 * the same request as pusher-java-client 2.4.4's HttpAuthorizer (BaseHttpAuthClient.performAuthRequest:
 * POST, the form of the ConnectionFactory, no redirect, no cache), which opens its connection with
 * the system authorities only. HttpsURLConnection still checks the host name.
 */
final class PrivateCaAuthorizer implements Authorizer {

    private final URL endPoint;
    private final ConnectionFactory form;
    private final SSLSocketFactory sockets;

    PrivateCaAuthorizer(URL endPoint, ConnectionFactory form, SSLSocketFactory sockets) {
        this.endPoint = endPoint;
        this.form = form;
        this.sockets = sockets;
    }

    @Override
    public synchronized String authorize(String channelName, String socketId) throws AuthorizationFailureException {
        HttpsURLConnection connection = null;
        try {
            form.setChannelName(channelName);
            form.setSocketId(socketId);
            String body = form.getBody();
            connection = (HttpsURLConnection) endPoint.openConnection();
            connection.setSSLSocketFactory(sockets);
            connection.setDoOutput(true);
            connection.setDoInput(true);
            connection.setInstanceFollowRedirects(false);
            connection.setRequestMethod("POST");
            connection.setRequestProperty("Content-Type", form.getContentType());
            connection.setRequestProperty("charset", form.getCharset());
            connection.setRequestProperty("Content-Length", "" + body.getBytes().length);
            connection.setUseCaches(false);
            DataOutputStream out = new DataOutputStream(connection.getOutputStream());
            out.writeBytes(body);
            out.flush();
            out.close();
            int status = connection.getResponseCode();
            InputStream in = status == 200 ? connection.getInputStream() : connection.getErrorStream();
            String response = in == null ? "" : read(in);
            if (status != 200) {
                throw new AuthorizationFailureException("authentication returned HTTP " + status);
            }
            return response;
        } catch (IOException e) {
            throw new AuthorizationFailureException(e);
        } finally {
            if (connection != null) {
                connection.disconnect();
            }
        }
    }

    private static String read(InputStream in) throws IOException {
        try {
            ByteArrayOutputStream bytes = new ByteArrayOutputStream();
            byte[] buffer = new byte[4096];
            for (int n; (n = in.read(buffer)) > 0; ) {
                bytes.write(buffer, 0, n);
            }
            return bytes.toString("UTF-8");
        } finally {
            in.close();
        }
    }
}
