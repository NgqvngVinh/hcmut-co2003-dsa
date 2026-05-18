#include "RopeTextBuffer.h"

int main(int argc, char** argv) {
    // Test CHUNK_SIZE = 8 enforcement
    Rope rope;
    
    // Test 1: Insert string longer than 8 characters - should be split into chunks
    string longStr = "This is a very long string that exceeds 8 characters";
    cout << "Testing insert of long string: \"" << longStr << "\"" << endl;
    cout << "Length: " << longStr.length() << " characters" << endl;
    
    rope.insert(0, longStr);
    cout << "After insert, rope content: \"" << rope.toString() << "\"" << endl;
    cout << "Rope length: " << rope.length() << endl;
    
    // Test 2: Verify charAt works correctly
    cout << "\nTesting charAt:" << endl;
    int testLen = (10 < rope.length()) ? 10 : rope.length();
    for (int i = 0; i < testLen; i++) {
        cout << "charAt(" << i << ") = '" << rope.charAt(i) << "'" << endl;
    }
    
    cout << "\nCHUNK_SIZE = 8 enforcement test completed!" << endl;
    return 0;
}
