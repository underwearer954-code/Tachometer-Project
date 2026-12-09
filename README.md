# RPM Pattern Lab

Design, share, and preview patterns for an 8×8 LED tachometer. The browser-based simulator needs no Arduino, account, or install. This GitHub Pages copy is separate from the original private site.

## Publish with GitHub Pages

1. Create a GitHub repository, for example `rpm-pattern-lab`. On GitHub Free, use a **public** repository for Pages. That makes the source and published page public; don't upload private files.
2. Extract the ZIP and upload `index.html`, `RpmLabBench.ino`, `README.md`, and `.nojekyll` directly to the root of the repository's `main` branch. Don't upload the ZIP as the website or nest the files in another folder.
3. In the repository, open **Settings → Pages**. Under **Build and deployment**, choose **Deploy from a branch**, then **main** and **/(root)**. Save.
4. Once deployed, use **Visit site** in Pages settings and share the HTTPS link.

[GitHub's Pages setup instructions](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)

## Make and exchange presets

- Choose a built-in pattern or **Blank canvas**, then click **Load preset**.
- Pick a color and RPM step, then click or drag across the grid. Scrub the RPM slider or click **Play sweep**.
- Use **Save copy** to keep a pattern in your current browser, or **Export JSON** to send it to someone else. The recipient opens the app and clicks **Import JSON**. A shared URL does not sync designs, saved copies, or USB settings. Export any patterns from the original site before switching to this copy.

## Optional: mirror the preview over USB

Open the HTTPS page directly in desktop Chrome or Edge. Under **USB bench preview → Arduino setup**, download `RpmLabBench.ino`. This temporary bench sketch is for the LED preview, not for reading the motorcycle's RPM.

Install **Adafruit NeoPixel** in Arduino IDE. Back up your existing tachometer sketch, then upload the bench sketch; the default data pin is **D6**. Close Serial Monitor and Serial Plotter. Keep the bike disconnected, power the matrix from its separate regulated 5 V supply with a shared ground, and click **Connect Arduino** in the browser. Use **Test matrix corners** if you need to adjust orientation. Re-upload your original sketch to restore tachometer operation.
