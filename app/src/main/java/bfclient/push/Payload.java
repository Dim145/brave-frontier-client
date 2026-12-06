package bfclient.push;

/**
 * A push message of the server, decrypted ({"v":…,"c":…,"t":…,"b":…,"g":…}), read the same whatever
 * contract the client registered with (docs/push-notifications.md § 3.4 of the server repository):
 * <ul>
 * <li>"v":2: categories raid, event, gift, friend, server, and the tags of contract 2;</li>
 * <li>"v":1: the words of contract 1 (raid, evenement, cadeau, ami, serveur; tags cadeau,
 * campagne-N, ami-demande…), from a server older than contract 2, or a message queued before the
 * client switched. They are read as the words of contract 2, so that both versions of a message
 * go to the same channel and replace each other (same tag).</li>
 * </ul>
 * Any other version, a category that the version does not have, or an empty text: the message is
 * dropped. Plain Java, unit-tested on the JVM (app/src/jvmTest).
 */
final class Payload {

    /** Server categories, in the order of their bits (raid 1, event 2, gift 4, friend 8, server 16). */
    static final String[] CATEGORIES = {"raid", "event", "gift", "friend", "server"};
    /** The same categories in contract 1, same order. */
    static final String[] CONTRACT1_CATEGORIES = {"raid", "evenement", "cadeau", "ami", "serveur"};

    /** Fixed tags of contract 1, and their contract 2 word. */
    private static final String[][] CONTRACT1_TAGS = {
            {"cadeau", "gift"},
            {"ami-demande", "friend-request"},
            {"ami-accepte", "friend-accepted"},
            {"raid-manche", "raid-round"},
            {"raid-recompenses", "raid-rewards"},
            {"serveur", "server"},
    };
    /** Tags of contract 1 that end with a number, and their contract 2 prefix. */
    private static final String[][] CONTRACT1_TAG_PREFIXES = {
            {"campagne-", "campaign-"},
            {"semaine-", "week-"},
    };

    final String category;
    final String title;
    final String body;
    final String tag;

    private Payload(String category, String title, String body, String tag) {
        this.category = category;
        this.title = title;
        this.body = body;
        this.tag = tag;
    }

    /** The message, its category and tag in the words of contract 2; null if it is to be dropped. */
    static Payload read(int version, String category, String title, String body, String tag) {
        if (body == null || body.isEmpty() || category == null) {
            return null;
        }
        String c;
        String g = tag == null ? "" : tag;
        if (version == 2) {
            c = index(CATEGORIES, category) >= 0 ? category : null;
        } else if (version == 1) {
            int i = index(CONTRACT1_CATEGORIES, category);
            c = i >= 0 ? CATEGORIES[i] : null;
            g = contract1Tag(g);
        } else {
            return null;
        }
        if (c == null) {
            return null;
        }
        return new Payload(c, title == null ? "" : title, body, g);
    }

    /** The contract 2 word of a contract 1 tag; a tag that is the same in both ("admin", "raid-N") as it is. */
    static String contract1Tag(String tag) {
        for (String[] t : CONTRACT1_TAGS) {
            if (t[0].equals(tag)) {
                return t[1];
            }
        }
        for (String[] p : CONTRACT1_TAG_PREFIXES) {
            if (tag.startsWith(p[0]) && isNumber(tag.substring(p[0].length()))) {
                return p[1] + tag.substring(p[0].length());
            }
        }
        return tag;
    }

    private static boolean isNumber(String s) {
        int start = s.startsWith("-") || s.startsWith("+") ? 1 : 0;
        if (s.length() <= start || s.length() > 20) {
            return false;
        }
        for (int i = start; i < s.length(); i++) {
            if (s.charAt(i) < '0' || s.charAt(i) > '9') {
                return false;
            }
        }
        return true;
    }

    static int index(String[] words, String w) {
        for (int i = 0; i < words.length; i++) {
            if (words[i].equals(w)) {
                return i;
            }
        }
        return -1;
    }
}
