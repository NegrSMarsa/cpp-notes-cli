#include "NoteCLI.h"
#include <cstring>
#include <iostream>
int main() {
  Note myJournal;
  char textBuffer[256];
  char command[50];
  while (true) {
    std::cout << "\nEnter command (add, list, delete, save, load, exit): ";
    std::cin >> command;
    std::cin.ignore();

    if (strcmp(command, "exit") == 0) {
      std::cout << "Goodbye!" << std::endl;
      break;
    } else if (strcmp(command, "add") == 0) {
      std::cout << "Enter note text: ";
      std::cin.getline(textBuffer, 256);
      myJournal.AddNote(textBuffer);
    } else if (strcmp(command, "list") == 0) {
      myJournal.ListNotes();
    } else if (strcmp(command, "delete") == 0) {
      int idx;
      std::cout << "Enter note number to delete: ";
      std::cin >> idx;
      std::cin.ignore(); // Очищаем буфер после ввода числа
      myJournal.DeleteNote(idx);
    } else if (strcmp(command, "save") == 0) {
      myJournal.SaveToFile();
    } else if (strcmp(command, "load") == 0) {
      myJournal.LoadFromFile();
    } else {
      std::cout << "Unknown command! Use 'add', 'list', 'delete', 'save', "
                   "'load' or 'exit'."
                << std::endl;
    }
  }
  return 0;
}
