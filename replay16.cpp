// Check the ten-vertex subgames using the joint-target proof format.
#define main original_joint_main
#include "replay_joint.cpp"
#undef main

int main(int argc, char **argv) {
  if (argc != 3 || !(file = fopen(argv[2], "rb")))
    return 2;
  string mode = argv[1];
  if (mode == "U") {
    Board b;
    b.b[0] = 3;
    for (int e : {10, 20, 21, 30, 41})
      b.take(e / 10, e % 10, false);
    b.fixed();
  } else if (mode == "C") {
    // Triangle, path, wedge plus disjoint edge, star.
    for (auto moves : {"102021", "102031", "304021", "102030"}) {
      Board b;
      b.b[0] = 3;
      for (int i = 0; i < 6; i += 2)
        b.take(moves[i] - '0', moves[i + 1] - '0', false);
      b.fixed();
    }
  } else {
    Board b;
    b.b[0] = 3;
    if (mode == "Q")
      b.take(1, 0, false);
    else if (mode == "S") {
      b.take(8, 0, false);
      b.take(9, 0, false);
      b.take(1, 0, true);
    } else
      return 2;
    b.open(all, 0);
  }
  require(fgetc(file) == EOF && !ferror(file), "trailing data or read failure");
  cout << "Verified " << mode << " bytes " << bytes << " open "
       << openSeen.size() << " fixed " << fixedSeen.size() << endl;
  fclose(file);
  return 0;
}
