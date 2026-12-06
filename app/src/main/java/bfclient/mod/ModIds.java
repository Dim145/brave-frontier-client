package bfclient.mod;

import java.util.HashSet;
import java.util.Set;

/** The mod ids of the "disabled_mods" preference. Plain Java, unit-tested on the JVM (app/src/jvmTest). */
final class ModIds {

    private ModIds() {
    }

    /** The ids of the preference: words separated by anything but letters, digits and "_". */
    static Set<String> parse(String value) {
        Set<String> ids = new HashSet<String>();
        for (String id : value.split("[^A-Za-z0-9_]+")) {
            if (!id.isEmpty()) {
                ids.add(id);
            }
        }
        return ids;
    }
}
