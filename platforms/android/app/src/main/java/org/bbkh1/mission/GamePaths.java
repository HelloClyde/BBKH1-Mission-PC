package org.bbkh1.mission;

import android.content.Context;
import java.io.File;

/** Assets and saves share the app's writable private external directory. */
final class GamePaths {
    static File root(Context context) {
        File parent = context.getExternalFilesDir(null);
        return new File(parent != null ? parent : context.getFilesDir(), "game");
    }
}
