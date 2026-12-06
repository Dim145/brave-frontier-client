package sg.gumi.bravefrontier;

import com.pusher.client.Authorizer;
import com.pusher.client.Pusher;
import com.pusher.client.PusherOptions;
import com.pusher.client.channel.PresenceChannel;
import com.pusher.client.channel.PresenceChannelEventListener;
import com.pusher.client.channel.PusherEvent;
import com.pusher.client.channel.User;
import com.pusher.client.connection.ConnectionEventListener;
import com.pusher.client.connection.ConnectionState;
import com.pusher.client.connection.ConnectionStateChange;
import com.pusher.client.util.HttpAuthorizer;
import com.pusher.client.util.UrlEncodedConnectionFactory;

import java.util.HashMap;
import java.util.Iterator;
import java.util.Set;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

public class BraveFrontierPusher {


    static class PresenceTask implements PresenceChannelEventListener {

        @Override
        public void onAuthenticationFailure(String message, Exception e) {
            System.out.println(String.format("PUSHER_FAIL: %s %s", message, e == null ? "" : e.getMessage()));
        }

        @Override
        public void onEvent(PusherEvent event) {
            String data = event.getData();
            // Not the data: it holds the players' ids, names and chat messages.
            System.out.println(String.format("Pusher onEvent %s (%d characters)", event.getEventName(),
                    data == null ? 0 : data.length()));
            BraveFrontierPusher.responsePusher(data);
        }

        @Override
        public void onSubscriptionSucceeded(String channelName) {
        }

        @Override
        public void onUsersInformationReceived(String channelName, Set<User> users) {

            Iterator<User> it = users.iterator();
            while (it.hasNext()) {
                userSubscribed(channelName, it.next());
            }

        }

        @Override
        public void userSubscribed(String channelName, User user) {
            System.out.println("pusher userSubscribed");
            String json = "{\"user_id\":\"" +
                    user.getId() +
                    "\",\"user_info\":" +
                    user.getInfo() +
                    "}";
            BraveFrontierPusher.responsePusherMemberAdded(json);
        }

        @Override
        public void userUnsubscribed(String channelName, User user) {
            System.out.println("pusher userUnsubscribed");
            String json = "{\"user_id\":\"" +
                    user.getId() +
                    "\"}";
            BraveFrontierPusher.responsePusherMemberRemoved(json);
        }



    }

    static class ConnectTask implements ConnectionEventListener {

        static class ConnectSchedule implements Runnable {
            final ConnectTask connectObj;

            ConnectSchedule(ConnectTask connect) {
                super();
                this.connectObj = connect;
            }

            public void run() {
                BraveFrontierPusher.connect();
            }
        }

        public void onConnectionStateChange(ConnectionStateChange state) {
            System.out.println("BraveFrontierPusher: " +
                    String.format("Connection state changed from [%s] to [%s]", state.getPreviousState(), state.getCurrentState()));
            if (state.getCurrentState() == ConnectionState.DISCONNECTED) {
                BraveFrontierPusher.getConnectionAttemptWorker().schedule(new ConnectSchedule(this), 5L, TimeUnit.SECONDS);
            }
        }

        public void onError(String message, String code, Exception ex) {
        }
    }

    final private static String API_KEY = "e772684d55b1f7b80fab";
    private static Authorizer authorizer;
    private static PresenceChannel channel;
    final private static ScheduledExecutorService connectionAttemptsWorker;
    private static Pusher pusher;
    /**
     * True when the socket would be TLS without a host name check: before Android 7 (API 24),
     * Java-WebSocket cannot ask for it (SSLParameters.setEndpointIdentificationAlgorithm), so the
     * client does not connect at all rather than connect unverified.
     */
    private static boolean refused;
    
    static {
        connectionAttemptsWorker = Executors.newSingleThreadScheduledExecutor();
    }
    
    public BraveFrontierPusher() {
    }
    
    static Pusher getPusher() {
        return pusher;
    }
    
    static ScheduledExecutorService getConnectionAttemptWorker() {
        return connectionAttemptsWorker;
    }
    
    public static void connect() {
        if (refused) {
            return;
        }
        pusher.connect();
    }
    
    public static void disconnect() {
        pusher.disconnect();
    }
    
    public static void initialize(String endPoint, String authKey, String userId, String userName, String apiKey) {
        HashMap<String, String> headers = new HashMap<>();
        headers.put("auth_key", authKey);
        headers.put("user_id", userId);
        headers.put("user_name", userName);
        // pusher-java-client 2.x: the extra form fields go through the connection factory.
        UrlEncodedConnectionFactory form = new UrlEncodedConnectionFactory(headers);
        PusherOptions options = new PusherOptions();
        // Guild raids on a private server (contract "bfrt1", docs/guild-raids.md of the
        // server): the WebSocket goes to the API host, the one of the authentication address
        // (https://<API>/bf/pusher/pres-auth.php), instead of ws.pusherapp.com. The server only
        // gives the key to the client that announces it (BraveFrontierJNI.getDeviceModel).
        pointToApiHost(options, endPoint);
        // HTTPS server under the player's CA: the authentication and the wss WebSocket trust it too
        // (the library alone only trusts the system authorities).
        javax.net.ssl.SSLSocketFactory sockets = privateCaSockets(endPoint);
        if (sockets != null) {
            try {
                options.setAuthorizer(new PrivateCaAuthorizer(new java.net.URL(endPoint), form, sockets));
                pusher = com.pusher.client.PrivateCaPusher.create(apiKey, options, sockets);
            } catch (java.net.MalformedURLException e) {
                sockets = null;
            }
        }
        if (sockets == null) {
            options.setAuthorizer(new HttpAuthorizer(endPoint, form));
            pusher = new Pusher(apiKey, options);
        }
        pusher.getConnection().bind(ConnectionState.ALL, new ConnectTask());
        connect();
    }
    
    // Sockets that trust the player's CA as well as the system, for an https address when the player
    // gave a CA (bfclient.server.Server.ca()); null otherwise, or if the CA cannot be read.
    static javax.net.ssl.SSLSocketFactory privateCaSockets(String endPoint) {
        String pem = bfclient.server.Server.ca();
        if (pem == null || endPoint == null || !endPoint.regionMatches(true, 0, "https:", 0, 6)) {
            return null;
        }
        try {
            return bfclient.server.Server.socketFactory(pem);
        } catch (Exception e) {
            System.out.println("BraveFrontierPusher: player CA not usable: " + e);
            return null;
        }
    }

    // Host, port and TLS of the WebSocket taken from the authentication address.
    static void pointToApiHost(PusherOptions options, String endPoint) {
        try {
            java.net.URL url = new java.net.URL(endPoint);
            boolean tls = "https".equalsIgnoreCase(url.getProtocol());
            int port = url.getPort() != -1 ? url.getPort() : url.getDefaultPort();
            options.setHost(url.getHost());
            options.setWsPort(port);
            options.setWssPort(port);
            options.setUseTLS(tls);
            // pusher-java-client 2.x: Java-WebSocket checks the host name on API 24 and later only.
            refused = tls && android.os.Build.VERSION.SDK_INT < 24;
            if (refused) {
                System.out.println("BraveFrontierPusher: wss without host name check before Android 7, not connecting");
            }
        } catch (java.net.MalformedURLException e) {
            System.out.println("BraveFrontierPusher: " + e);
        }
    }

    public static boolean isConnected() {
        if (pusher != null && pusher.getConnection().getState() == ConnectionState.CONNECTED) {
            return true;
        }
        return false;
    }
    
    // The game polls this about once a second: no log line. The original printed the channel, whose
    // name holds the raid room's secret token.
    public static boolean isSubscribed() {
        if (channel == null) {
            return false;
        }
        return channel.isSubscribed();
    }
    
    native public static void responsePusher(String data);
    
    
    native public static void responsePusherMemberAdded(String json);
    
    
    native public static void responsePusherMemberRemoved(String json);
    
    
    public static void subscribePresence(String channelName, String eventName) {
        try {
            String[] eventNames = new String[1];
            eventNames[0] = eventName;
            channel = pusher.subscribePresence(channelName, new PresenceTask(), eventNames);
        } catch(Exception ex) {
            System.out.println(ex);
        }
    }
    
    public static void trigger(String channelName, String eventName, String data) {
        channel.trigger(eventName, data);
    }
    
    public static void unsubscribeAll() {
        System.out.println("Pusher unsubscribeAll");
        if (channel != null) {
            System.out.println("Pusher unsubscribeAll: one channel");
            pusher.unsubscribe(channel.getName());
            channel = null;
        }
    }
}
