package cz.tabule.app;
import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.util.Base64;
import android.view.View;
import android.webkit.*;
import android.widget.Toast;
import java.io.*;

/** Okno s tabulí. Stránka je přibalená, aplikace nepotřebuje internet ani žádné oprávnění. */
public class MainActivity extends Activity {
  static final String HOST = "tabule.local";
  WebView web; ValueCallback<Uri[]> picker; byte[] pending;

  @Override public void onCreate(Bundle state) {
    super.onCreate(state);
    web = new WebView(this);
    setContentView(web);
    WebSettings s = web.getSettings();
    s.setJavaScriptEnabled(true); s.setDomStorageEnabled(true); s.setDatabaseEnabled(true);
    s.setTextZoom(100); s.setAllowFileAccess(false);
    web.setWebViewClient(new WebViewClient() {
      @Override public WebResourceResponse shouldInterceptRequest(WebView v, WebResourceRequest r) {
        if (HOST.equals(r.getUrl().getHost()) && "/".equals(r.getUrl().getPath())) {
          try { return new WebResourceResponse("text/html", "utf-8", getAssets().open("index.html")); } catch (IOException e) { }
        }
        return new WebResourceResponse("text/plain", "utf-8", new ByteArrayInputStream(new byte[0]));
      }
      @Override public boolean shouldOverrideUrlLoading(WebView v, String url) { return true; }
    });
    web.setWebChromeClient(new WebChromeClient() {
      @Override public boolean onShowFileChooser(WebView v, ValueCallback<Uri[]> cb, FileChooserParams p) {
        if (picker != null) picker.onReceiveValue(null);
        picker = cb;
        String[] a = p.getAcceptTypes();
        boolean img = a != null && a.length > 0 && a[0].startsWith("image");
        Intent i = new Intent(Intent.ACTION_GET_CONTENT).addCategory(Intent.CATEGORY_OPENABLE).setType(img ? "image/*" : "*/*");
        i.putExtra(Intent.EXTRA_ALLOW_MULTIPLE, p.getMode() == FileChooserParams.MODE_OPEN_MULTIPLE);
        try { startActivityForResult(i, 1); } catch (Exception e) { picker = null; return false; }
        return true;
      }
    });
    web.addJavascriptInterface(new Bridge(), "AndroidApp");
    web.loadUrl("https://" + HOST + "/");
  }

  class Bridge {
    @JavascriptInterface public void save(final String name, final String mime, String data) {
      final byte[] bytes = Base64.decode(data, Base64.DEFAULT);
      runOnUiThread(new Runnable() { public void run() {
        pending = bytes;
        Intent i = new Intent(Intent.ACTION_CREATE_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE).setType(mime).putExtra(Intent.EXTRA_TITLE, name);
        try { startActivityForResult(i, 2); } catch (Exception e) { say("Soubor nejde uložit"); }
      } });
    }
  }

  void say(String t) { Toast.makeText(this, t, Toast.LENGTH_LONG).show(); }

  @Override protected void onActivityResult(int req, int res, Intent d) {
    if (req == 1 && picker != null) {
      Uri[] out = null;
      if (res == RESULT_OK && d != null) {
        if (d.getClipData() != null) {
          out = new Uri[d.getClipData().getItemCount()];
          for (int k = 0; k < out.length; k++) out[k] = d.getClipData().getItemAt(k).getUri();
        } else if (d.getData() != null) out = new Uri[]{ d.getData() };
      }
      picker.onReceiveValue(out); picker = null;
    } else if (req == 2) {
      if (res == RESULT_OK && d != null && d.getData() != null && pending != null) {
        try { OutputStream o = getContentResolver().openOutputStream(d.getData()); o.write(pending); o.close(); say("Uloženo"); }
        catch (Exception e) { say("Soubor se nepodařilo uložit"); }
      }
      pending = null;
    }
  }

  @Override public void onWindowFocusChanged(boolean f) {
    super.onWindowFocusChanged(f);
    if (f) web.setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
  }
  @Override public void onBackPressed() { moveTaskToBack(true); }
}
