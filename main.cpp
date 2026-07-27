#include <fstream>
#include <iostream>
#include <string>
#include <tgbot/tgbot.h>

int main() {
    std::ifstream file("TOKEN.txt");

    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл TOKEN.txt" << std::endl;
        return 1;
    }

    std::string token;
    std::getline(file, token);
    file.close();

    if (token.empty()) {
        std::cerr << "Файл TOKEN.txt пуст." << std::endl;
        return 1;
    }

    TgBot::Bot bot(token);

    bot.getEvents().onCommand("start", [&bot](TgBot::Message::Ptr message) {
        bot.getApi().sendMessage(message->chat->id, "Привет! Я живой бот на C++");
    });

    bot.getEvents().onAnyMessage([&bot](TgBot::Message::Ptr message) {
        if (!message->text.empty() && message->text[0] == '/') {
            return;
        }

        bot.getApi().sendMessage(message->chat->id,
                                 "Ты написал: " + message->text);
    });

    try {
        std::cout << "Bot username: "
                  << bot.getApi().getMe()->username << std::endl;

        TgBot::TgLongPoll longPoll(bot);

        while (true) {
            longPoll.start();
        }

    } catch (const TgBot::TgException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}