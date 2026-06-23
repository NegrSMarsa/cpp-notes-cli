#include "NoteCLI.h"
#include <cstring>
#include <fstream>
#include <iostream>

Note::Note() {
  char temp[256];
  std::cout << "Input the title: ";
  std::cin.getline(temp, 256);
  note = new char[strlen(temp) + 1];
  strcpy(note, temp);
  std::cout << "Input the capacity: ";
  std::cin >> cap;
  list = new char *[cap];
  cnt = 0;
  std::cin.ignore();
}

Note::Note(const char *text, int &c) {
  cap = c;
  cnt = 0;

  note = new char[strlen(text) + 1];
  strcpy(note, text);
  list = new char *[cap];
}

Note::~Note() {
  delete[] note;
  for (int i = 0; i < cnt; ++i) {
    delete[] list[i];
  }
  delete[] list;
}

void Note::AddNote(const char *text) {
  if (cnt >= cap) {
    std::cout << "Notebook is full!" << std::endl;
    return;
  }
  list[cnt] = new char[strlen(text) + 1];
  strcpy(list[cnt], text);
  cnt++;
}

void Note::ListNotes() const {
  std::cout << "===" << note << "===" << std::endl;
  if (cnt == 0) {
    std::cout << "Empty." << std::endl;
    return;
  }
  for (int i = 0; i < cnt; ++i) {
    std::cout << (i + 1) << ": " << list[i] << std::endl;
  }
}

void Note::DeleteNote(int &ix) {
  int rix = ix - 1;
  if (rix < 0 || rix >= cnt) {
    std::cout << "Invalid index!" << std::endl;
    return;
  }
  delete[] list[rix];
  for (int i = rix; i < cnt - 1; ++i) {
    list[i] = list[i + 1];
  }
  cnt--;
  std::cout << "Note has been removed!" << std::endl;
}

void Note::SaveToFile() const {
  char filename[300];
  strcpy(filename, note);
  strcat(filename, ".txt");
  std::ofstream out(filename);
  if (!out.is_open()) {
    std::cout << "Error!" << std::endl;
    return;
  }
  out << cnt << std::endl;
  for (int i = 0; i < cnt; ++i) {
    out << list[i] << std::endl;
  }
  out.close();
  std::cout << "Saved to " << filename << std::endl;
}

void Note::LoadFromFile() {
  char filename[300];
  strcpy(filename, note);
  strcat(filename, ".txt");

  std::ifstream in(filename); // Открываем файл для чтения

  if (!in.is_open()) {
    std::cout << "No saved file found for this notebook (or error opening)."
              << std::endl;
    return;
  }

  // Прежде чем загружать новые, очистим старые заметки из памяти, если они есть
  for (int i = 0; i < cnt; ++i) {
    delete[] list[i];
  }
  cnt = 0;

  int savedCnt = 0;
  in >> savedCnt;
  in.ignore(); // Пропускаем перевод строки после числа

  char buffer[256];
  for (int i = 0; i < savedCnt; ++i) {
    if (cnt >= cap) {
      std::cout << "Reached capacity limit while loading!" << std::endl;
      break;
    }

    in.getline(buffer, 256);

    // Выделяем динамическую память под считанную строку
    list[cnt] = new char[strlen(buffer) + 1];
    strcpy(list[cnt], buffer);
    cnt++;
  }

  in.close();
  std::cout << "Loaded " << cnt << " notes from " << filename << std::endl;
}

// void Note::GiveTitle() {
//   std::cout << "Input the title: ";
//   std::cin >> note;
// }
