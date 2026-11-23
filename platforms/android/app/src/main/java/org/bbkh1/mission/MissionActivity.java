package org.bbkh1.mission;

import org.libsdl.app.SDLActivity;

/** SDL runs the original native C entry with a writable distribution root. */
public final class MissionActivity extends SDLActivity {
    @Override protected String[] getArguments() {
        return new String[] {"--data-root", GamePaths.root(this).getAbsolutePath()};
    }
}
