#pragma once
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <list>
#include <ctime>
#include <string>
#include <vector>

class MusicManager {
public:
    struct Track {
        uint64_t id = 0;
        std::string title;
        std::string singers;
        double duration = 0.0;
    };

private:
    std::vector<Track> mainPlaylist;
    std::deque<Track> upNextQueue;
    std::list<Track> listeningHistory;

    size_t currentTrackIndex = 0;
    size_t maxHistorySize;
    size_t saveStep;
    size_t addedSinceSave = 0;

    uint64_t generateUniqueId() const;

public:
    MusicManager(size_t maxHistory = 50, size_t saveInterval = 5);

    uint64_t addToPlaylist(const std::string& title, const std::string& singers, double duration);
    void playTrackByIndex(size_t index);
    void skipTracks(int offset);
    void swapTracks(size_t index1, size_t index2);

    uint64_t playNext(const std::string& title, const std::string& singers, double duration);
    uint64_t addToQueue(const std::string& title, const std::string& singers, double duration);
    void playNextAvailable();

    void addToHistory(const Track& track);
    void removeFromHistory(uint64_t trackId);
    void saveHistoryToFile(const std::string& filename = "history.txt") const;
};
