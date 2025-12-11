#include <iostream>
#include "tree.h"
using namespace std;

int main() {
    Tree<string> story;

    // ===== SAMPLE STORY FOR TESTING =====
    //
    // [1] TEXT: You wake up in a quiet meadow. NEXT: 2, 3
    // [2] TEXT: You follow a narrow dirt trail. NEXT: 4
    // [3] TEXT: You approach a dark cave entrance. NEXT: 4, 5
    // [4] TEXT: You find an ancient wooden door. NEXT: 6
    // [5] TEXT: A river blocks your path. NEXT: 6
    // [6] TEXT: You reach the forgotten ruins. NEXT:
    //
    // This matches the project story format and allows testing
    // multiple branches, shared children, and an ending.

    story.createRoot("1", "You wake up in a quiet meadow.");
    story.addNode("1", "2", "You follow a narrow dirt trail.");
    story.addNode("1", "3", "You approach a dark cave entrance.");

    story.addNode("2", "4", "You find an ancient wooden door.");
    story.addNode("3", "4", "You find an ancient wooden door."); // shared child
    story.addNode("3", "5", "A river blocks your path.");

    story.addNode("4", "6", "You reach the forgotten ruins.");
    story.addNode("5", "6", "You reach the forgotten ruins."); // shared child

    // Print tree for debugging
    cout << "===== TEST STORY TREE =====" << endl;
    story.printAll();
    cout << "===========================" << endl << endl;

    // Now try playing the game
    story.playGame();

    return 0;
}
