package org.servo.servoshell

import android.app.Activity
import android.app.AlertDialog
import android.content.Intent
import android.net.Uri
import android.os.Build
import android.provider.Settings
import androidx.core.content.FileProvider
import org.json.JSONObject
import java.io.File
import java.net.URL
import java.security.MessageDigest
import java.util.concurrent.atomic.AtomicBoolean

internal object FlameUpdate {
    private val checking = AtomicBoolean(false)
    private const val repo = "Im7ames/flame-browser"

    private fun version(text: String): List<Int>? {
        if (!Regex("[0-9]+\\.[0-9]+\\.[0-9]+").matches(text)) return null
        return text.split(".").map { it.toIntOrNull() ?: return null }
    }

    private fun stream(address: String) = URL(address).openConnection().apply {
        connectTimeout = 15000
        readTimeout = 60000
        setRequestProperty("User-Agent", "Flame-Android")
    }.getInputStream()

    fun check(activity: Activity) {
        if (activity.applicationInfo.flags and android.content.pm.ApplicationInfo.FLAG_DEBUGGABLE != 0) return
        if (!checking.compareAndSet(false, true)) return
        Thread {
            try {
                val current = version(activity.packageManager.getPackageInfo(activity.packageName, 0).versionName ?: "") ?: return@Thread
                val release = stream("https://api.github.com/repos/$repo/releases/latest").bufferedReader().use { JSONObject(it.readText()) }
                if (release.getBoolean("draft") || release.getBoolean("prerelease")) return@Thread
                val tag = release.getString("tag_name")
                if (!tag.startsWith("v")) return@Thread
                val latest = version(tag.drop(1)) ?: return@Thread
                val first = latest.indices.firstOrNull { latest[it] != current[it] } ?: return@Thread
                if (latest[first] < current[first]) return@Thread
                val assets = release.getJSONArray("assets")
                val asset = (0 until assets.length()).map { assets.getJSONObject(it) }.firstOrNull { it.getString("name") == "Flame-android.apk" } ?: return@Thread
                val size = asset.getLong("size")
                if (size !in 1L..1000000000L) return@Thread
                val folder = File(activity.cacheDir, "updates").apply { mkdirs() }
                val apk = File(folder, "Flame.apk")
                val digest = MessageDigest.getInstance("SHA-256")
                val tmp = File.createTempFile("download", ".part", folder)
                try {
                    var total = 0L
                    stream("https://github.com/$repo/releases/download/$tag/Flame-android.apk").use { input ->
                        tmp.outputStream().use { out ->
                            val buffer = ByteArray(65536)
                            while (true) {
                                val n = input.read(buffer)
                                if (n < 0) break
                                total += n
                                require(total <= size)
                                digest.update(buffer, 0, n)
                                out.write(buffer, 0, n)
                            }
                        }
                    }
                    val hash = digest.digest().joinToString("") { "%02x".format(it) }
                    require(total == size && "sha256:$hash" == asset.getString("digest"))
                    require(tmp.renameTo(apk))
                } finally { tmp.delete() }
                activity.runOnUiThread {
                    if (activity.isFinishing || activity.isDestroyed) return@runOnUiThread
                    fun confirm() {
                        AlertDialog.Builder(activity).setTitle("Flame $tag is ready")
                            .setMessage("Install the update? Android will close Flame during installation.")
                            .setNegativeButton("Later", null)
                            .setPositiveButton("Install") { _, _ ->
                                if (Build.VERSION.SDK_INT >= 26 && !activity.packageManager.canRequestPackageInstalls()) {
                                    activity.startActivity(Intent(Settings.ACTION_MANAGE_UNKNOWN_APP_SOURCES, Uri.parse("package:" + activity.packageName)))
                                    confirm()
                                } else {
                                    val uri = FileProvider.getUriForFile(activity, activity.packageName + ".updates", apk)
                                    activity.startActivity(Intent(Intent.ACTION_VIEW).setDataAndType(uri, "application/vnd.android.package-archive")
                                        .addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION))
                                }
                            }.show()
                    }
                    confirm()
                }
            } catch (failure: Exception) {
                android.util.Log.w("Flame", "Update check failed", failure)
            } finally { checking.set(false) }
        }.start()
    }
}
