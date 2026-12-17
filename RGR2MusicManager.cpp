#include "music_manager.h"

#include <algorithm>
#include <fstream>
#include <sstream>

MusicManager::MusicManager(size_t m_limit, int k_save, const std::string& file_name)
    : max_history(m_limit == 0 ? 1 : m_limit),
    save_every_k(k_save),
    history_file(file_name) {
}

std::string MusicManager::trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string MusicManager::singersToString(const Track& t) {
    std::string result;
    for (size_t i = 0; i < t.singers.size(); ++i) {
        if (i > 0) result += ", ";
        result += t.singers[i];
    }
    return result;
}

void MusicManager::addToHistory(const Track& t) {
    history.push_front(t);

    if (history.size() > max_history) {
        history.pop_back();
    }

    added_count++;
    if (save_every_k > 0 && added_count >= save_every_k) {
        saveHistory();
        added_count = 0;
    }
}

void MusicManager::loadPlaylist(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return;
    }

    playlist.clear();
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string id_s, title_s, singers_s, dur_s;

        if (!std::getline(ss, id_s, '|')) continue;
        if (!std::getline(ss, title_s, '|')) continue;
        if (!std::getline(ss, singers_s, '|')) continue;
        if (!std::getline(ss, dur_s, '|')) continue;

        Track t;
        t.id = std::stoi(trim(id_s));
        t.title = trim(title_s);
        t.duration = std::stoi(trim(dur_s));

        std::stringstream s_stream(singers_s);
        std::string one_singer;
        while (std::getline(s_stream, one_singer, ',')) {
            one_singer = trim(one_singer);
            if (!one_singer.empty()) {
                t.singers.push_back(one_singer);
            }
        }

        playlist.push_back(t);
    }

    if (!playlist.empty()) {
        current = 0;
        has_current = true;
    }
    else {
        current = 0;
        has_current = false;
    }
}

void MusicManager::playTrack(size_t n) {
    if (n == 0 || n > playlist.size()) {
        return;
    }
    current = n - 1;
    has_current = true;
    const Track& t = playlist[current];
    addToHistory(t);
}

void MusicManager::skip(int delta) {
    if (playlist.empty() || !has_current) {
        return;
    }
    int next_pos = static_cast<int>(current) + delta;
    if (next_pos < 0) next_pos = 0;
    if (next_pos >= static_cast<int>(playlist.size())) {
        next_pos = static_cast<int>(playlist.size()) - 1;
    }
    current = static_cast<size_t>(next_pos);
    const Track& t = playlist[current];
    addToHistory(t);
}

void MusicManager::swapTracks(size_t a, size_t b) {
    if (a == 0 || b == 0 || a > playlist.size() || b > playlist.size()) {
        return;
    }
    std::swap(playlist[a - 1], playlist[b - 1]);
}

void MusicManager::queueFront(const Track& t) {
    queue.push_front(t);
}

void MusicManager::queueBack(const Track& t) {
    queue.push_back(t);
}

void MusicManager::playNext() {
    if (!queue.empty()) {
        Track t = queue.front();
        queue.pop_front();
        addToHistory(t);
        return;
    }
    skip(1);
}

void MusicManager::removeFromHistory(int id) {
    size_t old_size = history.size();
    history.remove_if([id](const Track& t) { return t.id == id; });
    if (history.size() < old_size) {
        saveHistory();
    }
}

void MusicManager::saveHistory() const {
    std::ofstream out(history_file);
    for (const auto& t : history) {
        out << t.id << " | " << t.title << " | "
            << singersToString(t) << " | " << t.duration << "\n";
    }
}

const std::vector<Track>& MusicManager::getPlaylist() const {
    return playlist;
}

const std::deque<Track>& MusicManager::getQueue() const {
    return queue;
}

const std::list<Track>& MusicManager::getHistory() const {
    return history;
}

size_t MusicManager::getCurrentIndex() const {
    return current;
}

bool MusicManager::hasCurrent() const {
    return has_current;
}