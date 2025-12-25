#include "oal.hpp"
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <sstream>

namespace fs = std::filesystem;

int main() {
    OpenALPlayer player;

    std::cout << "WAV Плеер на OpenAL\n\n";

    while (true) {
        std::cout << "Выберите действие:\n";
        std::cout << "  1 - Выбрать файл из папки music\n";
        std::cout << "  0 - Ввести путь к файлу\n";
        std::cout << "  q - Выход из программы\n";
        std::cout << "> ";

        std::string choiceStr;
        std::cin >> std::ws;
        std::getline(std::cin, choiceStr);

        if (choiceStr == "q") {
            return 0;
        }

        bool useMusicFolder = (choiceStr == "1");
        if (!useMusicFolder && choiceStr != "0") {
            std::cout << "Неправильный выбор.\n\n";
            continue;
        }

        std::string filename;

        if (useMusicFolder) {
            const fs::path musicDir = "music";
            if (!fs::exists(musicDir) || !fs::is_directory(musicDir)) {
                std::cout << "Папка 'music' не найдена.\n\n";
                continue;
            }

            std::vector<fs::path> wavFiles;
            for (const auto& entry : fs::directory_iterator(musicDir)) {
                if (entry.is_regular_file() && entry.path().extension() == ".wav") {
                    wavFiles.push_back(entry.path());
                }
            }

            if (wavFiles.empty()) {
                std::cout << "В папке music нет WAV файлов.\n\n";
                continue;
            }

            std::cout << "\nДоступные файлы:\n";
            for (size_t i = 0; i < wavFiles.size(); ++i) {
                std::cout << "  " << (i + 1) << ". " << wavFiles[i].filename().string() << "\n";
            }

            std::cout << "\nВведите номер/имя файла или 'q' для выхода: ";
            std::string input;
            std::getline(std::cin, input);

            if (input == "q" ) {
                return 0;
            }

            try {
                size_t num = std::stoul(input);
                if (num >= 1 && num <= wavFiles.size()) {
                    filename = wavFiles[num - 1].string();
                } else {
                    std::cout << "Нет такого номера.\n\n";
                    continue;
                }
            } catch (...) {
                filename = (musicDir / input).string();
                if (!fs::exists(filename)) {
                    std::cout << "Файл '" << input << "' не найден в папке music.\n\n";
                    continue;
                }
            }
        } else {
            std::cout << "Введите путь к WAV файлу или 'q' для выхода: ";
            std::getline(std::cin, filename);

            if (filename == "q") {
                return 0;
            }

            if (!fs::exists(filename)) {
                std::cout << "Файл не найден: " << filename << "\n\n";
                continue;
            }
        }

        std::cout << "\nЗагрузка файла: " << filename << "\n";
        if (!player.loadWAV(filename)) {
            std::cout << "Ошибка загрузки файла.\n\n";
            continue;
        }

        float volume = 1.0f;
        while (true) {
            std::cout << "Введите громкость (например: 0.5, 2, 1) или Enter для 1.0: ";
            std::string volStr;
            std::getline(std::cin, volStr);

            if (volStr.empty()) {
                volume = 1.0f;
                break;
            }

            std::stringstream ss(volStr);
            float temp;
            if (ss >> temp && ss.eof()) {  
                volume = (temp < 0.0f) ? 0.0f : temp;
                break;
            } else {
                std::cout << "Неверный формат.\n";
            }
        }

        player.setVolume(volume);
        std::cout << "Громкость установлена: " << volume << "\n";
        std::cout << "\nВоспроизведение начато.\n";
        std::cout << "Команды:\n";
        std::cout << "  v <число>  - изменить громкость\n";
        std::cout << "  p          - пауза / возобновить\n";
        std::cout << "  s          - остановить и вернуться в главное меню\n";
        std::cout << "  q          - выйти из программы\n\n";

        player.play();

        std::string line;
        while (true) {
            if (!player.isPlaying() && !player.isPaused()) {
                std::cout << "\nВоспроизведение закончилось.\n\n";
                break;
            }

            if (player.isPaused()) {
                std::cout << "[ПАУЗА] > ";
            } else {
                std::cout << "[ПРОИГРЫВАЕТ] > ";
            }

            if (!std::getline(std::cin, line)) {
                std::cout << "\nОшибка ввода.\n";
                break;
            }

            if (line == "q") {
                player.stop();
                return 0;
            }

            if (line == "s") {
                player.stop();
                std::cout << "Воспроизведение остановлено.\n\n";
                break;
            }

            if (line == "p") {
                player.pause();  
                if (player.isPaused()) {
                    std::cout << "Пауза.\n";
                } else {
                    std::cout << "Воспроизведение продолжено.\n";
                }
                continue;
            }

            if (line.substr(0, 1) == "v") {
                std::string arg = line.substr(1);

                if (arg.empty()) {
                    std::cout << "Укажите значение громкости после v\n";
                    continue;
                }

                std::stringstream ss(arg);
                float newVolume;
                if (!(ss >> newVolume) || !ss.eof()) {
                    std::cout << "Неверное значение громкости.\n";
                    continue;
                }
                if (newVolume < 0.0f) newVolume = 0.0f;

                player.setVolume(newVolume);
                std::cout << "Громкость изменена: " << newVolume << "\n";
                continue;
            }

            if (!line.empty()) {
                std::cout << "Неизвестная команда.\n";
            }
        }

        player.stop();
    }

    return 0;
}