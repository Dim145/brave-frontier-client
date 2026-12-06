package bfclient.test;

import java.util.Objects;

/** The assertions of the JVM tests (scripts/jvm-test.sh), without a test library. */
public final class Check {

    static int passed;
    static int failed;

    private Check() {
    }

    public static void equal(String what, Object expected, Object actual) {
        if (Objects.equals(expected, actual)) {
            passed++;
        } else {
            failed++;
            System.out.println("FAIL " + what + "\n  expected: " + expected + "\n  actual:   " + actual);
        }
    }

    public static void isTrue(String what, boolean condition) {
        equal(what, true, condition);
    }

    public static int failed() {
        return failed;
    }

    public static int passed() {
        return passed;
    }
}
