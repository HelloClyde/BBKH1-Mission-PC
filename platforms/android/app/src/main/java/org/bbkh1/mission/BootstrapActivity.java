package org.bbkh1.mission;

import android.app.Activity;
import android.os.Bundle;
import android.content.Intent;
import android.view.Gravity;
import android.widget.TextView;
import java.io.*;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

/** Extract bootstrap data off the UI thread, preserving player settings and saves. */
public final class BootstrapActivity extends Activity {
    private TextView status;

    @Override public void onCreate(Bundle saved) {
        super.onCreate(saved);
        status = new TextView(this);
        status.setGravity(Gravity.CENTER);
        status.setTextSize(24);
        status.setTextColor(0xffffd676);
        status.setBackgroundColor(0xff23170b);
        status.setText("正在准备游戏资源…");
        setContentView(status);
        new Thread(this::prepareAndLaunch, "mission-bootstrap").start();
    }

    /** Publish a version marker only after every resource has been extracted. */
    private void prepareAndLaunch() {
        try {
            File root = GamePaths.root(this);
            if (!root.isDirectory() && !root.mkdirs()) throw new IOException("无法创建游戏目录");
            File marker = new File(root, ".bootstrap-version");
            String version = marker.isFile() ? new String(Files.readAllBytes(marker.toPath()), "UTF-8") : "";
            if (!BuildConfig.DATA_REVISION.equals(version)) {
                unpack(root);
                Files.write(marker.toPath(), BuildConfig.DATA_REVISION.getBytes("UTF-8"));
            }
            runOnUiThread(() -> {
                if (!isFinishing() && !isDestroyed()) {
                    startActivity(new Intent(this, MissionActivity.class));
                    finish();
                }
            });
        } catch (Exception error) {
            runOnUiThread(() -> status.setText("资源准备失败：" + error.getMessage()));
        }
    }

    /** Keep extraction inside the game directory and replace files only when complete. */
    private void unpack(File root) throws IOException {
        String prefix = root.getCanonicalPath() + File.separator;
        byte[] buffer = new byte[65536];
        try (ZipInputStream zip = new ZipInputStream(new BufferedInputStream(getAssets().open("base-data.zip")))) {
            ZipEntry entry;
            while ((entry = zip.getNextEntry()) != null) {
                File target = new File(root, entry.getName());
                if (!target.getCanonicalPath().startsWith(prefix)) throw new IOException("资源路径无效");
                if (entry.isDirectory()) continue;
                String name = entry.getName();
                if (name.endsWith(".lysav") || (target.exists() &&
                    (name.equals("mission-pc.ini") || name.equals("data/LyxzConfigInf.txt")))) continue;
                File parent = target.getParentFile();
                if (!parent.isDirectory() && !parent.mkdirs()) throw new IOException("无法创建资源目录");
                File temporary = File.createTempFile("mission-", ".tmp", parent);
                try {
                    try (OutputStream output = new BufferedOutputStream(new FileOutputStream(temporary))) {
                        int count;
                        while ((count = zip.read(buffer)) != -1) output.write(buffer, 0, count);
                    }
                    Files.move(temporary.toPath(), target.toPath(), StandardCopyOption.REPLACE_EXISTING);
                } finally {
                    if (temporary.exists()) temporary.delete();
                }
            }
        }
    }
}
