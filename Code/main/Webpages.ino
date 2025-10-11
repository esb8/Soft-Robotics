#include "Global.h"

// Server setup stuff dw bout it 
void onJavaScript(void) {
    Serial.println("onJavaScript(void)");
		server.setContentLength(jquery_min_js_v3_2_1_gz_len);
		server.sendHeader(F("Content-Encoding"), F("gzip"));
    server.send_P(200, "text/javascript",
                reinterpret_cast<const char*>(jquery_min_js_v3_2_1_gz),
                jquery_min_js_v3_2_1_gz_len);
}

String logBuffer;
String logMessage(String text) {
  logBuffer += text;
  return logBuffer;
}


void ServerSetup() {
    server.on("/jquery.min.js", HTTP_GET, onJavaScript);

    /*return index page which is stored in serverIndex */
    server.on("/style.css", HTTP_GET, [](){
    server.send_P(200, "text/css", style_css);
    });


    server.on("/", HTTP_GET, []()   {
    server.sendHeader("Connection", "close");
    server.send_P(200, "text/html", serverIndex); });

    server.on("/serverIndex", HTTP_GET, []()
              {
    server.sendHeader("Connection", "close");
    server.send_P(200, "text/html", serverIndex); });
    /*handling uploading firmware file */

    server.on("/serial", HTTP_GET, []() {
    String html = "<meta http-equiv='refresh' content='1'><h3>Serial Monitor</h3>";
    html += "<pre>";
    html += logBuffer;
    html += "</pre>";
    server.send(200, "text/html", html);
    });
    
    server.on(
        "/update", HTTP_POST, []()
        {
    server.sendHeader("Connection", "close");
    server.send_P(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
    ESP.restart(); },
        []()
        {
            HTTPUpload &upload = server.upload();
            if (upload.status == UPLOAD_FILE_START)
            {
                Serial.printf("Update: %s\n", upload.filename.c_str());
                if (!Update.begin(UPDATE_SIZE_UNKNOWN))
                { // start with max available size
                    Update.printError(Serial);
                }
            }
            else if (upload.status == UPLOAD_FILE_WRITE)
            {
                /* flashing firmware to ESP*/
                if (Update.write(upload.buf, upload.currentSize) != upload.currentSize)
                {
                    Update.printError(Serial);
                }
            }
            else if (upload.status == UPLOAD_FILE_END)
            {
                if (Update.end(true))
                { // true to set the size to the current progress
                    Serial.printf("Update Success: %u\nRebooting...\n", upload.totalSize);
                }
                else
                {
                    Update.printError(Serial);
                }
            }
        });
}