#ifndef NOTECLI
#define NOTECLI
class Note {
private:
  char *note;
  int cap;
  char **list;
  int cnt;

public:
  Note();
  Note(const char *text, int &c);
  ~Note();
  void AddNote(const char *text);
  void ListNotes() const;
  void GiveTitle();
  void DeleteNote(int &index);
  void SaveToFile() const;
  void LoadFromFile();
};

#endif // !NOTECLI
