#include "Playlist.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

MusicManager::MusicManager(size_t maxHistory, size_t saveInterval)
    : maxHistorySize(maxHistory), saveStep(saveInterval) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
}
uint64_t MusicManager::generateUniqueId() const{
    while (true)

{
    uint64_t candidate = static_cast<uint64_t>(std::rand())+1;
    bool exists = false;

    for (const auto& t : mainPlaylist)
    {
        if(t.id == candidate)
        {
            exists = true;
            break;
        }
    }
    if(!exists)
    {
        for(const auto& t : listeningHistory)
        {
            if(t.id == candidate)
            {
                exists = true;
                break;
            }
        }
    }
    if(!exists)
    {
        return candidate;
    }
}
}

uint64_t MusicManager::addToPlaylist(const std::string& title, const std::string& singers, double duration)
{
    uint64_t id = generateUniqueId();
    mainPlaylist.push_back({id, title, singers, duration});
    return id;
}

uint64_t MusicManager::playNext(const std::string& title, const std::string& singers, double duration)
{
    uint64_t id = generateUniqueId();
    upNextQueue.push_front({id, title, singers, duration});
    return id;
}

uint64_t MusicManager::addToQueue(const std::string& title, const std::string& singers, double duration)
{
    uint64_t id = generateUniqueId();
    upNextQueue.push_back({id, title, singers, duration});
    return id;
}

void MusicManager::playTrackByIndex(size_t index) {
    if (index >= mainPlaylist.size()) {
        throw std::out_of_range("Неверный номер трека в плейлисте");
    }

    currentTrackIndex = index;
    const Track& track = mainPlaylist[currentTrackIndex];
    std::cout << "Играет из плейлиста: " << track.singers << " - " << track.title << '\n';
    addToHistory(track);
}

void MusicManager::skipTracks(int offset) {
    if (mainPlaylist.empty()) {
        return;
    }

    long long newIndex = static_cast<long long>(currentTrackIndex) + offset;

    if (newIndex < 0) {
        newIndex = 0;
    } else if (newIndex >= static_cast<long long>(mainPlaylist.size())) {
        newIndex = static_cast<long long>(mainPlaylist.size()) - 1;
    }

    playTrackByIndex(static_cast<size_t>(newIndex));
}

void MusicManager::swapTracks(size_t index1, size_t index2) {
    if (index1 >= mainPlaylist.size() || index2 >= mainPlaylist.size()) {
        throw std::out_of_range("Индекс трека для обмена выходит за пределы плейлиста");
    }

    std::swap(mainPlaylist[index1], mainPlaylist[index2]);
}


void MusicManager::playNextAvailable() {
    if (!upNextQueue.empty()) {
        Track track = upNextQueue.front();
        upNextQueue.pop_front();

        std::cout << "Играет из очереди: " << track.singers << " - " << track.title << '\n';
        addToHistory(track);
        return;
    }

    if (!mainPlaylist.empty() && currentTrackIndex < mainPlaylist.size()) {
        playTrackByIndex(currentTrackIndex);
        if (currentTrackIndex + 1 < mainPlaylist.size()) {
            ++currentTrackIndex;
        }
    } else {
        std::cout << "Нет доступных треков для воспроизведения\n";
    }
}

void MusicManager::addToHistory(const Track& track) {
    listeningHistory.push_front(track);

    while (listeningHistory.size() > maxHistorySize) {
        listeningHistory.pop_back();
    }

    ++addedSinceSave;
    if (saveStep > 0 && addedSinceSave >= saveStep) {
        saveHistoryToFile("history.txt");
        addedSinceSave = 0;
    }
}

void MusicManager::removeFromHistory(uint64_t trackId) {
    size_t oldSize = listeningHistory.size();

    listeningHistory.remove_if([trackId](const Track& t) { return t.id == trackId; });

    if (listeningHistory.size() != oldSize) {
        saveHistoryToFile("history.txt");
    }
}

void MusicManager::saveHistoryToFile(const std::string& filename) const {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << '\n';
        return;
    }

    for (const auto& track : listeningHistory) {
        outFile << track.id << " | " << track.title << " | " << track.singers << " | "
                << track.duration << "s\n";
    }
}
