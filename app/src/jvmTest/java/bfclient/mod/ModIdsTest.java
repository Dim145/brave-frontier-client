package bfclient.mod;

import bfclient.test.Check;
import java.util.Arrays;
import java.util.HashSet;

/** The ids of the "disabled_mods" preference (ModIds.parse). */
public final class ModIdsTest {

    private ModIdsTest() {
    }

    public static void run() {
        Check.equal("empty", new HashSet<String>(), ModIds.parse(""));
        Check.equal("separators", new HashSet<String>(Arrays.asList("accounts", "time", "shop", "push")),
                ModIds.parse(" accounts,time; shop|push "));
        Check.isTrue("whole ids only", !ModIds.parse("accountsx").contains("accounts"));
    }
}
