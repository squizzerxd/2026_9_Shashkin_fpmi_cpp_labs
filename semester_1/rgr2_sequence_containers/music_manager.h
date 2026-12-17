#ifndef MUSIC_MANAGER_H
#define MUSIC_MANAGER_H

#include <cstddef>
#include <deque>
#include <list>
#include <string>
#include <vector>

struct Track {
    int id;
    std::string title;
    std::vector<std::string> singers;
    int duration;
};

class MusicManager {
private:
    std::vector<Track> playlist;
    std::deque<Track> queue;
    std::list<Track> history;

    size_t current = 0;
    bool has_current = false;

    size_t max_history;
    int save_every_k;
    int added_count = 0;
    std::string history_file;

    static std::string trim(const std::string& s);
    static std::string singersToString(const Track& t);
    void addToHistory(const Track& t);

public:
    MusicManager(size_t m_limit, int k_save, const std::string& file_name = "history.txt");

    void loadPlaylist(const std::string& filename);

    void playTrack(size_t n);
    void skip(int delta);
    void swapTracks(size_t a, size_t b);

    void queueFront(const Track& t);
    void queueBack(const Track& t);
    void playNext();

    void removeFromHistory(int id);
    void saveHistory() const;

    const std::vector<Track>& getPlaylist() const;
    const std::deque<Track>& getQueue() const;
    const std::list<Track>& getHistory() const;
    size_t getCurrentIndex() const;
    bool hasCurrent() const;
};

#endif