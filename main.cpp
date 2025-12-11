#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "tree.h"
using namespace std;

/*
   COMBINED MAIN FOR TESTING WITHOUT CURL OR OPENAI

   This version:
   1. Reads story.txt directly (must exist)
   2. Parses nodes
   3. Builds Tree<string>
   4. Calls playGame()
*/

// Raw node structure
struct StoryNodeRaw {
    string id;
    string text;
    vector<string> children;
};

// Parse story.txt using the same rules as assignment
vector<StoryNodeRaw> parseStoryFile(const string &filename) {
    ifstream fin(filename);
    vector<StoryNodeRaw> nodes;

    if (!fin.is_open()) {
        cerr << "Could not open story file." << endl;
        return nodes;
    }

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        StoryNodeRaw node;

        size_t idStart = line.find('[');
        size_t idEnd = line.find(']');
        if (idStart == string::npos || idEnd == string::npos) continue;

        node.id = line.substr(idStart + 1, idEnd - idStart - 1);

        size_t textPos = line.find("TEXT:");
        size_t nextPos = line.find("NEXT:");
        if (textPos == string::npos || nextPos == string::npos) continue;

        node.text = line.substr(textPos + 5, nextPos - (textPos + 5));

        string nextPart = line.substr(nextPos + 5);
        stringstream ss(nextPart);
        string temp;

        while (getline(ss, temp, ',')) {
            while (!temp.empty() && temp.front() == ' ')
                temp.erase(0, 1);
            if (!temp.empty())
                nodes.push_back(node), node.children.push_back(temp);
        }

        nodes.push_back(node);
    }

    return nodes;
}

int main() {
    cout << "Loading story from story.txt..." << endl;

    vector<StoryNodeRaw> rawNodes = parseStoryFile("story.txt");
    if (rawNodes.empty()) {
        cerr << "Story was empty or invalid." << endl;
        return 1;
    }

    Tree<string> adventureTree;

    // 1. Create root
    adventureTree.createRoot(rawNodes[0].id, rawNodes[0].text);

    // Helper: get text by ID
    auto getTextById = [&](const string& id) -> string {
        for (const auto& n : rawNodes)
            if (n.id == id) return n.text;
        return "";
    };

    // 2. Build all node connections
    for (const auto &parentRaw : rawNodes) {
        for (const string &childId : parentRaw.children) {
            adventureTree.addNode(parentRaw.id, childId, getTextById(childId));
        }
    }

    cout << "Story successfully loaded into your dynamic tree!" << endl << endl;

    // Optional debugging print:
    // adventureTree.printAll();

    // 3. Play the story
    adventureTree.playGame();

    return 0;
}
