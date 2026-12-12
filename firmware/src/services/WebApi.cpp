
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <esp_system.h>
#include <cstdio>
#include "services/WebPage.hpp"
#include "services/WebApi.hpp"

static WebServer server(80);
static CommandHandler executeCommand = nullptr;
static bool webReady = false;

// Zabezpieczenie znakow specjalnych w JSON.
static std::string escapeJson(const std::string& text) {
    std::string result;

    for (unsigned char c : text) {

        if (c == '"' || c == '\\') {
            result += '\\';
            result += static_cast<char>(c);

        } else if (c < 32) {
            char buffer[7];

            std::snprintf(
                buffer, sizeof(buffer),
                "\\u%04x",
                static_cast<unsigned int>(c)
            );

            result += buffer;

        } else {
            result += static_cast<char>(c);
        }
    }

    return result;
}

static void sendResult(
    const CommandResult& result,
    int httpStatus = 0
) {
    std::string json = "{\"ok\":";

    json += result.ok() ? "true" : "false";

    json += ",\"code\":";
    json += std::to_string(
        static_cast<int>(result.code)
    );

    json += ",\"message\":\"";
    json += escapeJson(result.message);
    json += "\"";

    json += ",\"slot\":";
    json += std::to_string(result.slot);
    json += "}";

    if (httpStatus == 0) {
        httpStatus = result.ok() ? 200 : 409;

        if (result.code == ExecutionCode::InvalidCommand)
            httpStatus = 400;
    }

    server.sendHeader("Cache-Control", "no-store");

    server.send(
        httpStatus,
        "application/json; charset=utf-8",
        json.c_str()
    );
}

bool startWebApi(CommandHandler handler) {

    executeCommand = handler;

    WiFi.mode(WIFI_AP);

    // Losowe haslo przy kazdym uruchomieniu.
    char password[24];

    unsigned long first = esp_random();
    unsigned long second = esp_random();

    std::snprintf(
        password, sizeof(password),
        "SC-%08lX%08lX", first, second
    );

    if (!WiFi.softAP("SpiceCarousel", password)) {
        Serial.println("ERROR: WiFi AP");
        return false;
    }

    Serial.println("WiFi: SpiceCarousel");
    Serial.print("Haslo: ");
    Serial.println(password);

    Serial.print("Adres: ");
    Serial.println(WiFi.softAPIP());

    static const char* headers[] = {
        "X-SpiceCarousel"
    };

    server.collectHeaders(headers, 1);

    server.on("/", HTTP_GET, []() {

    server.sendHeader("Cache-Control", "no-store");

    server.send_P(
        200,
        "text/html; charset=utf-8",
        WEB_PAGE
    );
    });

    server.on("/api/status", HTTP_GET, []() {
        sendResult(executeCommand("status", false));
    });

    server.on("/api/command", HTTP_POST, []() {

        if (server.header("X-SpiceCarousel") != "1") {
            sendResult({
                ExecutionCode::InvalidCommand,
                "Brak wymaganego naglowka", 0
            }, 403);

            return;
        }

        String body = server.arg("plain");

        if (body.length() == 0 ||
            body.length() > 256) {

            sendResult({
                ExecutionCode::InvalidCommand,
                "Nieprawidlowa dlugosc polecenia", 0
            });

            return;
        }

        std::string command(
            body.c_str(), body.length()
        );

        sendResult(executeCommand(command, false));
    });

    server.onNotFound([]() {
        server.send(
            404, "text/plain", "Not found"
        );
    });

    server.begin();
    webReady = true;

    return true;
}

void pollWebApi() {
    if (webReady)
        server.handleClient();
}
