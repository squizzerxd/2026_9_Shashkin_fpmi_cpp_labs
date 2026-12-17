#include "music_manager.h"
#include <iostream>
#include <windows.h>

void printTrack(const Track& t) {
    std::cout << "[" << t.id << "] " << t.title << " - ";
    for (size_t i = 0; i < t.singers.size(); ++i) {
        std::cout << t.singers[i] << (i + 1 < t.singers.size() ? ", " : "");
    }
    std::cout << " (" << t.duration << " сек.)\n";
}

int main() {
    SetConsoleOutputCP(65001);

    MusicManager player(3, 2, "my_history.txt");

    player.loadPlaylist("tracks.txt");
    std::cout << " Загруженный плейлист \n";
    for (const auto& t : player.getPlaylist()) {
        printTrack(t);
    }

    std::cout << "\n Воспроизведение и skip \n";
    player.playTrack(2);
    std::cout << "Сейчас играет: ";
    printTrack(player.getPlaylist()[player.getCurrentIndex()]);

    player.skip(1);
    std::cout << "После skip(1): ";
    printTrack(player.getPlaylist()[player.getCurrentIndex()]);

    player.swapTracks(1, 4);
    std::cout << "\n После swapTracks(1, 4) \n";
    for (const auto& t : player.getPlaylist()) {
        printTrack(t);
    }

    std::cout << "\n Очередь воспроизведения \n";
    player.queueBack({ 10, "Бонус в конце", {"Иван"}, 180 });
    player.queueFront({ 11, "Срочный трек", {"Ольга"}, 140 });
    for (const auto& t : player.getQueue()) {
        printTrack(t);
    }

    player.playNext();
    player.playNext();

    std::cout << "\nИстория прослушивания (последние сверху) \n";
    for (const auto& t : player.getHistory()) {
        printTrack(t);
    }

    player.removeFromHistory(11);
    std::cout << "\n История после удаления id 11 \n";
    for (const auto& t : player.getHistory()) {
        printTrack(t);
    }

    return 0;
}
