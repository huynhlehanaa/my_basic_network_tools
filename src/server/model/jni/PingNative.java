package server.model.jni;

public class PingNative {
    public native String ping(String target, int count, boolean recordRoute);
}