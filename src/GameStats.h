#ifndef GAMESTATS_H
#define GAMESTATS_H

class GameStats {
public:
    GameStats();

    void reset();

    void addScore(int points);
    int getScore() const;

    void setLevel(int lvl);
    int getLevel() const;

private:
    int score;
    int level;

};

#endif // GAMESTATS_H
