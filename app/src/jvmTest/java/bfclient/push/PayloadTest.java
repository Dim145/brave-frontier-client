package bfclient.push;

import bfclient.test.Check;

/** Messages of both contracts (Payload). */
public final class PayloadTest {

    private PayloadTest() {
    }

    private static String read(int v, String c, String g) {
        Payload p = Payload.read(v, c, "Title", "Text", g);
        return p == null ? null : p.category + " " + p.tag;
    }

    public static void run() {
        // Contract 2: every category, tags as they are.
        String[][] v2 = {{"raid", "raid-12"}, {"raid", "raid-round"}, {"raid", "raid-rewards"}, {"event", "week-7"},
                {"event", "campaign-3"}, {"gift", "gift"}, {"friend", "friend-request"}, {"friend", "friend-accepted"},
                {"server", "server"}, {"server", "admin"}};
        for (String[] m : v2) {
            Check.equal("v2 " + m[0] + " " + m[1], m[0] + " " + m[1], read(2, m[0], m[1]));
        }
        // Contract 1: every category and tag, read as contract 2.
        String[][] v1 = {{"raid", "raid-12", "raid raid-12"}, {"raid", "raid-manche", "raid raid-round"},
                {"raid", "raid-recompenses", "raid raid-rewards"}, {"evenement", "semaine-7", "event week-7"},
                {"evenement", "campagne-3", "event campaign-3"}, {"cadeau", "cadeau", "gift gift"},
                {"ami", "ami-demande", "friend friend-request"}, {"ami", "ami-accepte", "friend friend-accepted"},
                {"serveur", "serveur", "server server"}, {"serveur", "admin", "server admin"},
                {"serveur", "", "server "}, {"evenement", "semaine-x", "event semaine-x"}};
        for (String[] m : v1) {
            Check.equal("v1 " + m[0] + " " + m[1], m[2], read(1, m[0], m[1]));
        }
        // Each category of contract 1 goes to the channel of the same category of contract 2.
        for (int i = 0; i < Payload.CATEGORIES.length; i++) {
            Check.equal("same channel " + Payload.CONTRACT1_CATEGORIES[i],
                    read(2, Payload.CATEGORIES[i], "x"), read(1, Payload.CONTRACT1_CATEGORIES[i], "x"));
        }
        // Unknown category, a category of the other contract, unknown version, empty text: dropped.
        Check.equal("v2 unknown category", null, read(2, "guild", "x"));
        Check.equal("v1 unknown category", null, read(1, "guild", "x"));
        Check.equal("v2 with a contract 1 word", null, read(2, "cadeau", "cadeau"));
        Check.equal("v1 with a contract 2 word", null, read(1, "gift", "gift"));
        Check.equal("version 0 (absent)", null, read(0, "raid", "x"));
        Check.equal("version 3", null, read(3, "raid", "x"));
        Check.equal("empty text", null, Payload.read(2, "raid", "t", "", "x"));
        Payload p = Payload.read(1, "cadeau", "", "Body", "cadeau");
        Check.equal("title and body kept", "|Body", p.title + "|" + p.body);
    }
}
