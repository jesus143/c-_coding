#include <iostream>
#include <string>
#include <cstdlib>
#include "httplib.h"   // Make sure httplib.h is in the same folder

// Speak using macOS "say"
void speak(const std::string &text) {
    std::string command = "say \"" + text + "\"";
    system(command.c_str());
}

int main() {
    httplib::Server server;

    // ---- /speak endpoint ----
    // server.Get("/speak", [](const httplib::Request &req, httplib::Response &res) {
    //     if (!req.has_param("text")) {
    //         res.set_content("Missing 'text' parameter", "text/plain");
    //         return;
    //     }

    //     std::string message = req.get_param_value("text");
    //     speak(message);

    //     res.set_content("Speaking: " + message, "text/plain");
    // });

    server.Get("/speak", [](const httplib::Request &req, httplib::Response &res) {
        if (!req.has_param("text")) {
            res.set_content("Missing text", "text/plain");
            return;
        }

        std::string text = req.get_param_value("text");
        std::string voice = req.has_param("voice") ? req.get_param_value("voice") : "Ava";

        std::string command = "say -v \"" + voice + "\" \"" + text + "\"";
        system(command.c_str());

        res.set_content("Speaking with voice: " + voice, "text/plain");
    });


    // ---- /time endpoint ----
    server.Get("/time", [](const httplib::Request &, httplib::Response &res) {
        system("say \"The current time is $(date +'%I:%M %p')\"");
        res.set_content("Time spoken", "text/plain");
    });

    std::cout << "Voice Assistant API running at http://localhost:8080\n";
    server.listen("0.0.0.0", 8080);

    return 0;
}
