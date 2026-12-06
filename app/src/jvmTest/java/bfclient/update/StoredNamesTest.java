package bfclient.update;

import bfclient.test.Check;
import java.util.ArrayList;
import java.util.Collections;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.TreeMap;

/** The renaming of the stored preferences (StoredNames, applied by Update in one commit). */
public final class StoredNamesTest {

    private StoredNamesTest() {
    }

    /** An install of a build older than 2026-12-06, with every key it can write. */
    static Map<String, Object> oldInstall() {
        Map<String, Object> m = new LinkedHashMap<String, Object>();
        m.put("serveur_adresse", "bf.example.org:9960");
        m.put("serveur_https", Boolean.TRUE);
        m.put("serveur_ca", "-----BEGIN CERTIFICATE-----\nMIIB\n-----END CERTIFICATE-----");
        m.put("serveur_fichiers", "https://files.example.org");
        m.put("effacement_en_attente", Boolean.TRUE);
        m.put("mods_desactives", "comptes, heure;boutique session push");
        m.put("push_adresse", "https://push.example.org/upABC");
        m.put("push_p256dh", "BKEY");
        m.put("push_auth", "AUTH");
        m.put("push_deja_inscrit", Boolean.TRUE);
        m.put("push_etat", "inscrit");
        m.put("push_coupe", Boolean.FALSE);
        m.put("notifications_demandees", Boolean.TRUE);
        return m;
    }

    /** The same install once renamed. */
    static Map<String, Object> renamed() {
        Map<String, Object> m = new TreeMap<String, Object>();
        m.put("server_address", "bf.example.org:9960");
        m.put("server_https", Boolean.TRUE);
        m.put("server_ca", "-----BEGIN CERTIFICATE-----\nMIIB\n-----END CERTIFICATE-----");
        m.put("server_files", "https://files.example.org");
        m.put("erase_pending", Boolean.TRUE);
        m.put("disabled_mods", "accounts, time;shop session push");
        m.put("push_address", "https://push.example.org/upABC");
        m.put("push_p256dh", "BKEY");
        m.put("push_auth", "AUTH");
        m.put("push_ever_registered", Boolean.TRUE);
        m.put("push_state", "registered");
        m.put("push_disabled", Boolean.FALSE);
        m.put("notifications_requested", Boolean.TRUE);
        return m;
    }

    /** What Update.preferences does to the stored map: removals, then puts, at once. */
    static Map<String, Object> apply(Map<String, Object> stored, StoredNames.Plan plan) {
        Map<String, Object> m = new TreeMap<String, Object>(stored);
        for (String k : plan.removals) {
            m.remove(k);
        }
        m.putAll(plan.puts);
        return m;
    }

    static Map<String, Object> migrate(Map<String, Object> stored) {
        return apply(stored, StoredNames.plan(stored));
    }

    public static void run() {
        // Fresh install: nothing stored, nothing to do.
        Check.isTrue("fresh install: empty plan", StoredNames.plan(new TreeMap<String, Object>()).isEmpty());

        // Old install with every key.
        Map<String, Object> old = oldInstall();
        StoredNames.Plan plan = StoredNames.plan(old);
        Check.equal("old install: removals", 11, plan.removals.size());
        Check.equal("old install: result", renamed(), migrate(old));
        Check.isTrue("old install: second run finds nothing", StoredNames.plan(migrate(old)).isEmpty());

        // Half migrated: some new keys written (with their own values), old ones left, others not copied yet.
        Map<String, Object> half = oldInstall();
        half.put("server_address", "bf.example.org:9960");
        half.put("push_state", "registered");
        half.put("erase_pending", Boolean.FALSE); // written after the copy: the new key wins
        half.remove("serveur_https");
        half.put("server_https", Boolean.TRUE);
        Map<String, Object> expected = renamed();
        expected.put("erase_pending", Boolean.FALSE);
        Check.equal("half migrated: result", expected, migrate(half));
        Check.isTrue("half migrated: second run finds nothing", StoredNames.plan(migrate(half)).isEmpty());

        // Values already new: nothing to do.
        Check.isTrue("new install: empty plan", StoredNames.plan(renamed()).isEmpty());

        // New keys that still hold old words are translated.
        Map<String, Object> words = new TreeMap<String, Object>();
        words.put("push_state", "sans_distributeur");
        words.put("disabled_mods", "connexion,attente,rechargement,langue");
        Map<String, Object> wordsDone = new TreeMap<String, Object>();
        wordsDone.put("push_state", "no_distributor");
        wordsDone.put("disabled_mods", "connection,wait,reload,language");
        Check.equal("old words under new keys", wordsDone, migrate(words));

        // Each push state and the empty state.
        String[][] states = {{"sans_serveur", "no_server"}, {"sans_distributeur", "no_distributor"},
                {"echec", "failed"}, {"inscrit", "registered"}, {"", ""}};
        for (String[] s : states) {
            Map<String, Object> m = new TreeMap<String, Object>();
            m.put("push_etat", s[0]);
            Check.equal("push state " + s[0], s[1], migrate(m).get("push_state"));
        }

        // A word that only contains an old id is not an id: kept.
        Map<String, Object> m = new TreeMap<String, Object>();
        m.put("mods_desactives", "comptesx boutique");
        Check.equal("mod ids: whole words only", "comptesx shop", migrate(m).get("disabled_mods"));

        // Interrupted at any point. Update writes the whole plan in one SharedPreferences commit, which
        // is atomic (all or nothing); the states below are those of a writer that is not: any subset of
        // the copies made, each old key removed only once its new key is written. From each of them,
        // the next run reaches the same state.
        Map<String, String> newKeyOf = new java.util.HashMap<String, String>();
        for (String[] k : StoredNames.KEYS) {
            newKeyOf.put(k[0], k[1]);
        }
        Map<String, Object> target = renamed();
        List<Object[]> ops = new ArrayList<Object[]>();
        for (String k : plan.removals) {
            ops.add(new Object[] {k, null});
        }
        for (Map.Entry<String, Object> e : plan.puts.entrySet()) {
            ops.add(new Object[] {e.getKey(), e.getValue()});
        }
        Random random = new Random(20261206L);
        boolean all = true;
        for (int trial = 0; trial < 500; trial++) {
            List<Object[]> shuffled = new ArrayList<Object[]>(ops);
            Collections.shuffle(shuffled, random);
            int n = random.nextInt(shuffled.size() + 1);
            Map<String, Object> partial = new TreeMap<String, Object>(oldInstall());
            for (Object[] op : shuffled.subList(0, n)) {
                if (op[1] == null) {
                    if (partial.containsKey(newKeyOf.get((String) op[0]))) {
                        partial.remove((String) op[0]);
                    }
                } else {
                    partial.put((String) op[0], op[1]);
                }
            }
            Map<String, Object> done = migrate(partial);
            if (!target.equals(done) || !StoredNames.plan(done).isEmpty()) {
                all = false;
                Check.equal("interrupted after " + n + " operations", target, done);
                break;
            }
        }
        Check.isTrue("interrupted: 500 random partial states reach the same state", all);

        // Every old key of the table has its new key in the renamed install, and no new key is an old one.
        HashSet<String> olds = new HashSet<String>();
        for (String[] k : StoredNames.KEYS) {
            olds.add(k[0]);
            Check.isTrue("new key " + k[1] + " present", target.containsKey(k[1]));
        }
        for (String k : target.keySet()) {
            Check.isTrue("no old key left: " + k, !olds.contains(k));
        }
    }
}
