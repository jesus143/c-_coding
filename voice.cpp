#include <iostream>
#include <string>
#include <cstdlib> // for system()

// Function to speak text using macOS 'say' command
void speak(const std::string& text) {
    std::string command = "say \"" + text + "\"";
    system(command.c_str());
}

int main() {
    std::string input;
    std::cout << "Welcome to C++ Voice Assistant!\n";
    std::cout << "Type 'exit' to quit.\n";

    while (true) {
        std::cout << "\nYou: ";
        std::getline(std::cin, input);

        if (input == "exit") {
            speak("Goodbye!");
            break;
        }

        // Simple responses
        if (input == "hello" || input == "hi") {
            speak("Hello! How are you?");
        } else if (input == "what time is it") {
            system("say \"The current time is $(date +'%I:%M %p')\"");
        } else if (input == "who are you") {
            speak("I am your C++ voice assistant!");
        } else if (input == "how are you") {
            speak("I am just a program, but I'm doing great!");
        } else {
            speak("You said: " + input);
        }
    }

    return 0;
}
