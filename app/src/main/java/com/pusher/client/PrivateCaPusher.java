package com.pusher.client;

import com.pusher.client.connection.websocket.WebSocketClientWrapper;
import com.pusher.client.connection.websocket.WebSocketListener;
import com.pusher.client.util.Factory;
import java.net.Proxy;
import java.net.URI;
import javax.net.ssl.SSLException;
import javax.net.ssl.SSLSocketFactory;

/**
 * A Pusher whose wss WebSocket trusts the player's CA (bfclient.server.Server.socketFactory) as well
 * as the system authorities. pusher-java-client 2.4.4 builds its WebSocket with a TLS context of its
 * own (WebSocketClientWrapper, system authorities only), and only its package-private constructor
 * Pusher(String, PusherOptions, Factory) lets another Factory in: hence this class in its package.
 * The host name is still checked: WebSocketClient.onSetSSLParameters (Java-WebSocket 1.5.3) sets
 * the "HTTPS" endpoint identification on the socket whatever its factory, on Android 7 and later
 * (BraveFrontierPusher does not open wss before).
 */
public final class PrivateCaPusher {

    private PrivateCaPusher() {
    }

    public static Pusher create(String apiKey, PusherOptions options, final SSLSocketFactory sockets) {
        return new Pusher(apiKey, options, new Factory() {
            @Override
            public WebSocketClientWrapper newWebSocketClientWrapper(URI uri, Proxy proxy, WebSocketListener listener)
                    throws SSLException {
                WebSocketClientWrapper client = super.newWebSocketClientWrapper(uri, proxy, listener);
                if ("wss".equals(uri.getScheme())) {
                    client.setSocketFactory(sockets);
                }
                return client;
            }
        });
    }
}
