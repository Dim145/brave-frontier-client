package bfclient.server;

import android.net.Uri;
import android.net.http.SslCertificate;
import android.net.http.SslError;
import android.os.Build;
import android.os.Bundle;
import java.io.ByteArrayInputStream;
import java.nio.charset.StandardCharsets;
import java.security.cert.Certificate;
import java.security.cert.CertificateFactory;
import java.security.cert.X509Certificate;
import java.util.Collection;
import java.util.List;
import java.util.Locale;

/**
 * The CA supplied by the player (Server.ca()), for the game's WebView: the native code adds it to
 * its own store (libbfmod), but the WebView only uses the system one. A certificate
 * rejected as "untrusted" is accepted only if it is signed by this CA, valid in date,
 * with no other error, and if it names the page's host (SubjectAltName). The WebView reports
 * only one error at a time ("untrusted" comes before "wrong name"): so the name is checked
 * here, otherwise another certificate from the same CA (a NAS, a router) would pass for the server.
 */
public final class CaTrust {

    private CaTrust() {
    }

    public static boolean accepts(SslError error) {
        String pem = Server.ca();
        if (pem == null || error == null || error.getPrimaryError() != SslError.SSL_UNTRUSTED
                || error.hasError(SslError.SSL_IDMISMATCH) || error.hasError(SslError.SSL_EXPIRED)
                || error.hasError(SslError.SSL_NOTYETVALID) || error.hasError(SslError.SSL_DATE_INVALID)
                || error.hasError(SslError.SSL_INVALID)) {
            return false;
        }
        try {
            X509Certificate leaf = x509(error.getCertificate());
            if (leaf == null || !namesHost(leaf, Uri.parse(error.getUrl()).getHost())) {
                return false;
            }
            leaf.checkValidity();
            CertificateFactory factory = CertificateFactory.getInstance("X.509");
            Collection<? extends Certificate> authorities =
                    factory.generateCertificates(new ByteArrayInputStream(pem.getBytes(StandardCharsets.US_ASCII)));
            for (Certificate ca : authorities) {
                try {
                    leaf.verify(ca.getPublicKey());
                    return true;
                } catch (Exception otherCa) {
                    // signed by another authority: try the next one
                }
            }
        } catch (Exception readError) {
            return false;
        }
        return false;
    }

    /** True if the certificate names this host: DNS name (wildcard "*." on the first level) or IP address. */
    static boolean namesHost(X509Certificate certificate, String host) {
        if (host == null || host.isEmpty()) {
            return false;
        }
        String h = host.toLowerCase(Locale.ROOT);
        if (h.startsWith("[") && h.endsWith("]")) {
            h = h.substring(1, h.length() - 1);
        }
        try {
            Collection<List<?>> names = certificate.getSubjectAlternativeNames();
            if (names == null) {
                return false;
            }
            for (List<?> name : names) {
                if (name.size() < 2 || !(name.get(0) instanceof Integer) || !(name.get(1) instanceof String)) {
                    continue;
                }
                int type = (Integer) name.get(0);
                String value = ((String) name.get(1)).toLowerCase(Locale.ROOT);
                if (type == 7 && ip(value).equals(ip(h))) {
                    return true;
                }
                if (type == 2 && (value.equals(h) || wildcard(value, h))) {
                    return true;
                }
            }
        } catch (Exception unreadable) {
            return false;
        }
        return false;
    }

    private static boolean wildcard(String pattern, String host) {
        if (!pattern.startsWith("*.") || pattern.length() < 4) {
            return false;
        }
        int dot = host.indexOf('.');
        return dot > 0 && host.substring(dot).equals(pattern.substring(1));
    }

    /** An IP address in a comparable form (expanded IPv6); the text as is otherwise. */
    private static String ip(String text) {
        try {
            if (text.indexOf(':') >= 0) {
                return java.net.InetAddress.getByName(text).getHostAddress();
            }
        } catch (Exception notAnIp) {
            // not an IPv6 address: compared as is
        }
        return text;
    }

    private static X509Certificate x509(SslCertificate certificate) throws Exception {
        if (certificate == null) {
            return null;
        }
        if (Build.VERSION.SDK_INT >= 29) {
            return certificate.getX509Certificate();
        }
        Bundle state = SslCertificate.saveState(certificate);
        byte[] der = state == null ? null : state.getByteArray("x509-certificate");
        if (der == null) {
            return null;
        }
        return (X509Certificate) CertificateFactory.getInstance("X.509").generateCertificate(new ByteArrayInputStream(der));
    }
}
