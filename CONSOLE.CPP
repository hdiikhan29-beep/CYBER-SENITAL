void clearInputBuffer() {
    cin.clear();
    cin.ignore(10000, '\n');
}

void clearScreen() {
    for (int i = 0; i < 25; i++) {
        cout << "\n";
    }
}

void pauseAndClear() {
    cout << "\nPress Enter to continue...";
    cin.ignore(10000, '\n'); 
    cin.get(); // ab naya Enter ka wait karo
    // clearScreen(); // <-- IS LINE KO HATA DO, yehi scroll ka masla hai
}

void simulateProcessing(string message, int steps = 4, int delayMs = 450) {
    (void)steps;
    (void)delayMs;
    cout << message << endl;
}void clearInputBuffer() {
    cin.clear();
    cin.ignore(10000, '\n');
}

void clearScreen() {
    for (int i = 0; i < 25; i++) {
        cout << "\n";
    }
}

void pauseAndClear() {
    cout << "\nPress Enter to continue...";
    clearInputBuffer();
    cin.get();
    clearScreen();
}

void simulateProcessing(string message, int steps = 4, int delayMs = 450) {
    (void)steps;
    (void)delayMs;
    cout << message << endl;
}
