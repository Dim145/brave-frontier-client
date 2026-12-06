package bfclient.update;

import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * The names a phone stores, from before the client's names were English (builds older than
 * 2026-12-06), and the plan that renames them in the "BFCLIENT" preferences. Plain Java, without
 * Android: the plan is computed from a copy of the preferences and applied by {@link Update} in one
 * commit, so it is unit-tested on the JVM (app/src/jvmTest).
 *
 * <p>For each old key present: its value goes to the new key when the new key is absent (translated
 * for push_state and disabled_mods), then the old key is removed. When both are present (a copy
 * already made), the new key wins and the old one is only removed. The values already stored under
 * the new keys are translated too when they still hold an old word. Applying the plan a second
 * time finds nothing to do.
 */
public final class StoredNames {

    /** Preference keys: old, new. */
    static final String[][] KEYS = {
            {"serveur_adresse", "server_address"},
            {"serveur_https", "server_https"},
            {"serveur_ca", "server_ca"},
            {"serveur_fichiers", "server_files"},
            {"effacement_en_attente", "erase_pending"},
            {"mods_desactives", "disabled_mods"},
            {"push_adresse", "push_address"},
            {"push_deja_inscrit", "push_ever_registered"},
            {"push_etat", "push_state"},
            {"push_coupe", "push_disabled"},
            {"notifications_demandees", "notifications_requested"},
    };

    /** Values of push_state: old, new. */
    static final String[][] PUSH_STATES = {
            {"sans_serveur", "no_server"},
            {"sans_distributeur", "no_distributor"},
            {"echec", "failed"},
            {"inscrit", "registered"},
    };

    /** Mod ids, as written in disabled_mods: old, new ("session" and "push" did not change). */
    static final String[][] MOD_IDS = {
            {"comptes", "accounts"},
            {"langue", "language"},
            {"heure", "time"},
            {"attente", "wait"},
            {"connexion", "connection"},
            {"rechargement", "reload"},
            {"boutique", "shop"},
    };

    private static final Pattern WORD = Pattern.compile("[A-Za-z0-9_]+");

    private StoredNames() {
    }

    /** What to write: the values to put (by new key) and the keys to remove. */
    public static final class Plan {
        public final Map<String, Object> puts = new LinkedHashMap<String, Object>();
        public final List<String> removals = new ArrayList<String>();

        public boolean isEmpty() {
            return puts.isEmpty() && removals.isEmpty();
        }
    }

    /** The plan for the stored preferences (key to value, as SharedPreferences.getAll gives them). */
    public static Plan plan(Map<String, ?> stored) {
        Plan plan = new Plan();
        for (String[] k : KEYS) {
            String oldKey = k[0];
            String newKey = k[1];
            Object current = stored.get(newKey);
            if (stored.containsKey(oldKey)) {
                if (current == null) {
                    current = stored.get(oldKey);
                    if (current != null) {
                        plan.puts.put(newKey, current);
                    }
                }
                plan.removals.add(oldKey);
            }
            if (current != null) {
                Object translated = translate(newKey, current);
                if (!translated.equals(current) || plan.puts.containsKey(newKey)) {
                    plan.puts.put(newKey, translated);
                }
            }
        }
        return plan;
    }

    /** The value of a new key, with the old words of its values replaced. */
    static Object translate(String newKey, Object value) {
        if (!(value instanceof String)) {
            return value;
        }
        String s = (String) value;
        if (newKey.equals("push_state")) {
            return word(PUSH_STATES, s);
        }
        if (newKey.equals("disabled_mods")) {
            Matcher m = WORD.matcher(s);
            StringBuffer out = new StringBuffer();
            while (m.find()) {
                m.appendReplacement(out, Matcher.quoteReplacement(word(MOD_IDS, m.group())));
            }
            m.appendTail(out);
            return out.toString();
        }
        return s;
    }

    private static String word(String[][] table, String s) {
        for (String[] w : table) {
            if (w[0].equals(s)) {
                return w[1];
            }
        }
        return s;
    }
}
