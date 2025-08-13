#include <iostream>
#include <cstdlib>  // rand, srand
#include <ctime>    // time
#include <thread>   // sleep_for
#include <chrono>   // chrono literals

using namespace std;

bool sendFrame(int frameNumber) {
    cout << "Sender: Sending Frame " << frameNumber << endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // simulate transmission delay

    bool ackReceived = (rand() % 2 == 0); // 50% chance to receive ACK

    if (ackReceived) {
        cout << "Receiver: Frame " << frameNumber << " received successfully." << endl;
        cout << "Receiver: Sending ACK for Frame " << frameNumber << endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(300)); // simulate ACK delay

        cout << "Sender: ACK for Frame " << frameNumber << " received.\n" << endl;
        return true;
    } else {
        cout << "Sender: ACK for Frame " << frameNumber << " lost. Retransmitting...\n" << endl;
        return false;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr))); // seed RNG

    const int totalFrames = 5;

    for (int frame = 1; frame <= totalFrames;) {
        if (sendFrame(frame)) {
            frame++; // move to next frame only if ACK received
        }
        // else retransmit same frame (do nothing)
    }

    cout << "All frames sent and acknowledged successfully." << endl;

    return 0;
}
