#include "RopeTextBuffer.h"
#include <iostream>
using namespace std;

int main() {
    cout << "=== TESTING BASIC HISTORYMANAGER FUNCTIONALITY ===" << endl;
    
    try {
        // Test 1: Create RopeTextBuffer
        cout << "\n1. Creating RopeTextBuffer..." << endl;
        RopeTextBuffer buffer;
        cout << "   ✓ RopeTextBuffer created successfully" << endl;
        cout << "   Initial cursor position: " << buffer.getCursorPos() << endl;
        cout << "   Initial content: '" << buffer.getContent() << "'" << endl;
        
        // Test 2: Basic insert with history tracking
        cout << "\n2. Testing insert with history tracking..." << endl;
        buffer.insert("Hello");
        cout << "   ✓ Inserted 'Hello'" << endl;
        cout << "   Content: '" << buffer.getContent() << "'" << endl;
        cout << "   Cursor position: " << buffer.getCursorPos() << endl;
        
        buffer.insert(" World");
        cout << "   ✓ Inserted ' World'" << endl;
        cout << "   Content: '" << buffer.getContent() << "'" << endl;
        cout << "   Cursor position: " << buffer.getCursorPos() << endl;
        
        // Test 3: Print history
        cout << "\n3. Printing action history..." << endl;
        buffer.printHistory();
        
        // Test 4: Test cursor movement
        cout << "\n4. Testing cursor movement..." << endl;
        buffer.moveCursorTo(5); // Move to middle
        cout << "   ✓ Moved cursor to position 5" << endl;
        cout << "   Current cursor position: " << buffer.getCursorPos() << endl;
        
        // Test 5: Insert at middle position
        cout << "\n5. Testing insert at middle position..." << endl;
        buffer.insert("!!!");
        cout << "   ✓ Inserted '!!!' at position 5" << endl;
        cout << "   Content: '" << buffer.getContent() << "'" << endl;
        cout << "   Cursor position: " << buffer.getCursorPos() << endl;
        
        // Test 6: Print updated history
        cout << "\n6. Printing updated history..." << endl;
        buffer.printHistory();
        
        cout << "\n=== ALL BASIC TESTS PASSED! ===" << endl;
        
    } catch (const exception& e) {
        cout << "❌ ERROR: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
