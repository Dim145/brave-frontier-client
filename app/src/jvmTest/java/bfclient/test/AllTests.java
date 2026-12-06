package bfclient.test;

/** Runs the JVM tests of the client's plain Java classes (scripts/jvm-test.sh). Exit code 1 on a failure. */
public final class AllTests {

    private AllTests() {
    }

    public static void main(String[] args) {
        bfclient.update.StoredNamesTest.run();
        bfclient.push.PayloadTest.run();
        bfclient.mod.ModIdsTest.run();
        System.out.println(Check.passed() + " checks passed, " + Check.failed() + " failed");
        System.exit(Check.failed() == 0 ? 0 : 1);
    }
}
