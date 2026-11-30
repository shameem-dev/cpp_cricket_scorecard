#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
using namespace std;

const int MAXOVERS = 20;
const int MAXB = 30;
const int BALLS_PER_OVER = 6;
const int MAX_WICKETS = 10;
const int PLAYERS = 11;
const int BOWLERS = 5;

// keeps asking until the user enters a number from lo to hi
int readInt(int lo, int hi) {
    int x = 0;
    cin >> x;
    while (cin.fail() || x < lo || x > hi) {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter " << lo << " to " << hi << ": ";
        cin >> x;
    }
    return x;
}

// record of one over; type[] holds 1 = runs, 2 = wicket, 3 = wide, 4 = no ball
struct Over {
    int run[MAXB];
    int type[MAXB];
    int balls;
    int legal;
    int runs;
    int wickets;
    int extras;
};

// prints one over, for example: Over 1: 1 4 wd nb+2 W 6 0 1 | Runs 16 Wkts 1 Extras 2
void showOver(Over o, int no) {
    cout << "Over " << no << ": ";
    for (int i = 0; i < o.balls; i++) {
        switch (o.type[i]) {
        case 1: cout << o.run[i]; break;
        case 2: cout << "W"; break;
        case 3: cout << "wd"; break;
        case 4: cout << "nb+" << o.run[i]; break;
        }
        cout << " ";
    }
    cout << "| Runs " << o.runs << " Wkts " << o.wickets << " Extras " << o.extras << "\n";
}

// runs and balls of one batsman, with strike rate
class Batsman {
private:
    int no;
    int runs;
    int balls;
    bool out;
public:
    // constructor: sets all values to 0
    Batsman() {
        no = 0;
        runs = 0;
        balls = 0;
        out = false;
    }

    void setNo(int n) {
        no = n;
    }

    void faceBall(int r, bool wicket) {
        runs = runs + r;
        balls++;
        if (wicket)
            out = true;
    }

    // strike rate = runs per 100 balls
    double strikeRate() {
        if (balls == 0)
            return 0;
        return runs * 100.0 / balls;
    }

    void show() {
        cout << "Batsman " << no << ": " << runs << " (" << balls << " balls)  SR "
             << fixed << setprecision(2) << strikeRate() << "  ";
        if (out)
            cout << "out\n";
        else
            cout << "not out\n";
    }

    // friend function: allowed to read the private data of Batsman
    friend bool moreRuns(Batsman a, Batsman b);
};

bool moreRuns(Batsman a, Batsman b) {
    return a.runs > b.runs;
}

// balls, runs and wickets of one bowler, with economy
class Bowler {
private:
    int no;
    int balls;
    int runs;
    int wickets;
public:
    Bowler() {
        no = 0;
        balls = 0;
        runs = 0;
        wickets = 0;
    }

    void setNo(int n) {
        no = n;
    }

    void addBall(int r, bool legalBall, bool wicket) {
        runs = runs + r;
        if (legalBall)
            balls++;
        if (wicket)
            wickets++;
    }

    bool hasBowled() {
        return balls > 0 || runs > 0;
    }

    // economy = runs per over
    double economy() {
        if (balls == 0)
            return 0;
        return runs * 6.0 / balls;
    }

    void show() {
        cout << "Bowler " << no << ": " << balls / BALLS_PER_OVER << "." << balls % BALLS_PER_OVER
             << " overs, " << runs << " runs, " << wickets << " wkts, Econ "
             << fixed << setprecision(2) << economy() << "\n";
    }
};

// totals of an innings, with overloaded operators
class Stats {
private:
    int runs, wickets, extras, balls;
public:
    Stats() {
        runs = 0;
        wickets = 0;
        extras = 0;
        balls = 0;
    }

    // second constructor with parameters (function overloading)
    Stats(int r, int w, int e, int b) {
        runs = r;
        wickets = w;
        extras = e;
        balls = b;
    }

    // operator overloading: a + b merges the stats of two innings
    Stats operator+(Stats other) {
        Stats sum;
        sum.runs = runs + other.runs;
        sum.wickets = wickets + other.wickets;
        sum.extras = extras + other.extras;
        sum.balls = balls + other.balls;
        return sum;
    }

    // operator overloading: a > b compares the runs
    bool operator>(Stats other) {
        return runs > other.runs;
    }

    int getRuns() { return runs; }
    int getWickets() { return wickets; }

    // friend: lets us write cout << stats
    friend ostream &operator<<(ostream &out, Stats s);
};

// operator overloading: cout << stats prints the totals
ostream &operator<<(ostream &out, Stats s) {
    out << s.runs << "/" << s.wickets << " in " << s.balls / BALLS_PER_OVER << "."
        << s.balls % BALLS_PER_OVER << " overs, Extras " << s.extras;
    if (s.balls > 0)
        out << ", Run rate " << fixed << setprecision(2) << s.runs * 6.0 / s.balls;
    return out;
}

// abstract class: it has pure virtual functions (= 0), so no object of it can be created
class Commentary {
public:
    // virtual destructor: deleting a derived object through a base pointer runs both destructors
    virtual ~Commentary() {
        cout << "Commentary destroyed.\n";
    }

    // pure virtual functions: every derived class must write its own version
    virtual string styleName() = 0;
    virtual string forRuns(int r) = 0;
    virtual string forWicket() = 0;
    virtual string forWide() = 0;
    virtual string forNoBall(int r) = 0;

    // chooses the virtual function for the ball type
    string say(int type, int r) {
        switch (type) {
        case 1:  return forRuns(r);
        case 2:  return forWicket();
        case 3:  return forWide();
        default: return forNoBall(r);
        }
    }
};

// derived classes: they override all the virtual functions in their own style
class T20Commentary : public Commentary {
public:
    ~T20Commentary() {
        cout << "T20Commentary destroyed.\n";
    }

    string styleName() { return "T20 (fast and loud)"; }

    string forRuns(int r) {
        if (r == 6) return "SIX! That is smashed into the stands!";
        if (r == 4) return "FOUR! Cracked through the covers!";
        if (r == 0) return "Dot ball. The pressure is building!";
        return "Quick running, every run counts in T20!";
    }

    string forWicket() { return "OUT! What a breakthrough, the crowd goes wild!"; }

    string forWide() { return "Wide ball! A free run for the batting side."; }

    string forNoBall(int r) {
        if (r > 0) return "No ball and runs off the bat! Big trouble for the bowler!";
        return "No ball! Extra run, and the bowler must bowl again.";
    }
};

class ODICommentary : public Commentary {
public:
    ~ODICommentary() {
        cout << "ODICommentary destroyed.\n";
    }

    string styleName() { return "ODI (balanced)"; }

    string forRuns(int r) {
        if (r == 6) return "SIX! Lofted cleanly over the ropes.";
        if (r == 4) return "FOUR! Well placed through the gap.";
        if (r == 0) return "Dot ball. Good tight bowling.";
        return "Singles and twos keep the scoreboard moving.";
    }

    string forWicket() { return "Wicket! The batting side needs to rebuild."; }

    string forWide() { return "Wide ball. One extra run."; }

    string forNoBall(int r) {
        if (r > 0) return "No ball, and the batsman makes the most of it.";
        return "No ball. One extra run to the batting side.";
    }
};

class TestCommentary : public Commentary {
public:
    ~TestCommentary() {
        cout << "TestCommentary destroyed.\n";
    }

    string styleName() { return "Test (calm and patient)"; }

    string forRuns(int r) {
        if (r == 6) return "SIX! A rare treat in a Test match.";
        if (r == 4) return "FOUR. Beautifully timed, no need to hurry.";
        if (r == 0) return "Dot ball. Solid defence, the batsman is in no hurry.";
        return "A nudge into the gap. Patience is the key.";
    }

    string forWicket() { return "Wicket! A big moment, the bowler's patience pays off."; }

    string forWide() { return "Wide. The bowler strays wide of the stumps."; }

    string forNoBall(int r) {
        if (r > 0) return "No ball, and the batsman scores off it.";
        return "No ball. A small lapse from the bowler.";
    }
};

// one team batting
class Innings {
private:
    string team;
    int number;
    int maxOvers;
    int target;
    Batsman bat[PLAYERS];
    Bowler bowl[BOWLERS];
    Over ov[MAXOVERS];
    int overs;
    int runs, wickets, extras, legal;
    int striker, nonStriker, nextIn;
    // pointer to the commentary object (it is created and deleted by Match)
    Commentary *com;
    // static member: one copy shared by all Innings objects
    static int totalInnings;

    void swapStrike() {
        int temp = striker;
        striker = nonStriker;
        nonStriker = temp;
    }

public:
    Innings();
    ~Innings();
    void begin(string t, int mo, int tg, Commentary *c);
    bool finished();
    void bowlOver(int b);
    void showScore();
    void showBatting();
    void showBowling();
    void showTopScorer();
    bool play();

    int getRuns() { return runs; }
    int getWickets() { return wickets; }
    Stats getStats() { return Stats(runs, wickets, extras, legal); }
    static int getTotal() { return totalInnings; }
};

int Innings::totalInnings = 0;

Innings::Innings() {
    team = "";
    number = 0;
    maxOvers = 0;
    target = 0;
    overs = 0;
    runs = 0;
    wickets = 0;
    extras = 0;
    legal = 0;
    striker = 0;
    nonStriker = 1;
    nextIn = 2;
    com = 0;
    for (int i = 0; i < PLAYERS; i++)
        bat[i].setNo(i + 1);
    for (int i = 0; i < BOWLERS; i++)
        bowl[i].setNo(i + 1);
}

Innings::~Innings() {
    cout << "Innings object destroyed.\n";
}

void Innings::begin(string t, int mo, int tg, Commentary *c) {
    team = t;
    maxOvers = mo;
    target = tg;
    com = c;
    totalInnings++;
    number = totalInnings;
}

// the innings ends after all overs, 10 wickets, or when the target is reached
bool Innings::finished() {
    if (overs == maxOvers)
        return true;
    if (wickets == MAX_WICKETS)
        return true;
    if (target > 0 && runs >= target)
        return true;
    return false;
}

// plays one over ball by ball; b is the bowler (0 to 4)
void Innings::bowlOver(int b) {
    // every value of the over starts at 0
    Over o = {};
    cout << "\n--- Over " << overs + 1 << " | Bowler " << b + 1
         << " | On strike: Batsman " << striker + 1
         << ", other end: Batsman " << nonStriker + 1 << " ---\n";

    while (o.legal < BALLS_PER_OVER && !finished()) {
        cout << "Ball " << o.legal + 1 << " (1.Runs 2.Wicket 3.Wide 4.No ball): ";
        int t = readInt(1, 4);
        int r = 0;
        int e = 0;
        bool legalBall = true;
        bool wicket = false;

        switch (t) {
        case 1:
            cout << "Runs (0-6): ";
            r = readInt(0, 6);
            break;
        case 2:
            wicket = true;
            break;
        case 3:
            e = 1;
            legalBall = false;
            break;
        case 4:
            cout << "Runs off bat (0-6): ";
            r = readInt(0, 6);
            e = 1;
            legalBall = false;
            break;
        }

        // commentary: the text depends on the object that com points to
        cout << "   Commentary: " << com->say(t, r) << "\n";

        // update the batsman and the bowler (a wide is not faced by the batsman)
        if (t != 3)
            bat[striker].faceBall(r, wicket);
        bowl[b].addBall(r + e, legalBall, wicket);

        // update the over and the innings totals
        o.runs = o.runs + r + e;
        runs = runs + r + e;
        o.extras = o.extras + e;
        extras = extras + e;
        if (legalBall) {
            o.legal++;
            legal++;
        }
        if (wicket) {
            o.wickets++;
            wickets++;
        }

        // save the ball for the over summary
        if (o.balls < MAXB) {
            o.type[o.balls] = t;
            o.run[o.balls] = r;
            o.balls++;
        }

        // who is on strike for the next ball? a wicket brings in the next batsman, odd runs make the batsmen cross
        if (wicket) {
            if (wickets < MAX_WICKETS) {
                striker = nextIn;
                nextIn++;
            }
        } else if (r % 2 == 1) {
            swapStrike();
        }
    }

    // store the over; the batsmen change ends
    ov[overs] = o;
    overs++;
    swapStrike();
    showOver(o, overs);
}

void Innings::showScore() {
    cout << "\n" << team << ": " << runs << "/" << wickets << " in "
         << legal / BALLS_PER_OVER << "." << legal % BALLS_PER_OVER << " overs\n";
    cout << "Extras: " << extras << "\n";
    if (legal > 0)
        cout << "Run rate: " << fixed << setprecision(2) << runs * 6.0 / legal << "\n";
    if (target > 0 && !finished())
        cout << "Target " << target << ": need " << target - runs << " runs from "
             << maxOvers * BALLS_PER_OVER - legal << " balls\n";
}

void Innings::showBatting() {
    cout << "\n" << team << " batting:\n";
    for (int i = 0; i < nextIn; i++)
        bat[i].show();
}

void Innings::showBowling() {
    cout << "\nBowling figures:\n";
    for (int i = 0; i < BOWLERS; i++)
        if (bowl[i].hasBowled())
            bowl[i].show();
}

void Innings::showTopScorer() {
    int best = 0;
    for (int i = 1; i < nextIn; i++)
        if (moreRuns(bat[i], bat[best]))
            best = i;
    cout << "Top scorer - ";
    bat[best].show();
}

// menu of one innings; returns false if the user chooses Exit
bool Innings::play() {
    cout << "\n========== INNINGS " << number << ": " << team << " batting ==========\n";
    if (target > 0)
        cout << "Target: " << target << " runs\n";
    int ch;
    do {
        cout << "\n1.Bowl next over\n2.Over summary\n3.Scorecard\n4.Batting card\n"
             << "5.Bowling card\n6.End innings\n7.Exit\nChoice: ";
        ch = readInt(1, 7);
        switch (ch) {
        case 1:
            if (finished())
                cout << "Innings is over.\n";
            else {
                cout << "Choose bowler (1-" << BOWLERS << "): ";
                int b = readInt(1, BOWLERS);
                bowlOver(b - 1);
            }
            break;
        case 2:
            if (overs == 0)
                cout << "No overs bowled yet.\n";
            for (int i = 0; i < overs; i++)
                showOver(ov[i], i + 1);
            break;
        case 3:
            showScore();
            break;
        case 4:
            showBatting();
            break;
        case 5:
            showBowling();
            break;
        case 6:
            if (finished()) {
                showScore();
                showTopScorer();
                return true;
            }
            cout << "Innings is not over yet.\n";
            break;
        }
    } while (ch != 7);
    return false;
}

// two teams, two innings and one commentary object
class Match {
private:
    string teamA, teamB;
    int overs;
    // base-class pointer: it will point to a T20, ODI or Test object
    Commentary *com;
    Innings first, second;
public:
    Match(string a, string b, int ov, int style) {
        teamA = a;
        teamB = b;
        overs = ov;
        // a base-class pointer can hold a derived object; the user's style decides which one
        if (style == 1)
            com = new T20Commentary();
        else if (style == 2)
            com = new ODICommentary();
        else
            com = new TestCommentary();
        cout << "\nMatch created: " << teamA << " vs " << teamB << ", " << overs
             << " overs, commentary: " << com->styleName() << "\n";
    }

    ~Match() {
        cout << "Match object destroyed.\n";
        // the Match created com, so the Match deletes it
        delete com;
    }

    void play();
    void showResult();
};

void Match::play() {
    first.begin(teamA, overs, 0, com);
    if (!first.play())
        return;
    // target for the second innings = first innings runs + 1
    second.begin(teamB, overs, first.getRuns() + 1, com);
    if (!second.play())
        return;
    showResult();
}

// uses the overloaded operators of Stats: << prints, > compares, + merges
void Match::showResult() {
    Stats a = first.getStats();
    Stats b = second.getStats();
    cout << "\n========== RESULT ==========\n";
    cout << teamA << ": " << a << "\n";
    cout << teamB << ": " << b << "\n";
    if (b > a)
        cout << teamB << " won by " << MAX_WICKETS - b.getWickets() << " wicket(s).\n";
    else if (a > b)
        cout << teamA << " won by " << a.getRuns() - b.getRuns() << " runs.\n";
    else
        cout << "Match tied.\n";
    cout << "Both innings together: " << a + b << "\n";
}

int main() {
    string a, b;
    cout << "Team A name (one word): ";
    cin >> a;
    cout << "Team B name (one word): ";
    cin >> b;
    cout << "Enter match overs (1-" << MAXOVERS << "): ";
    int matchOvers = readInt(1, MAXOVERS);
    cout << "Commentary style (1.T20  2.ODI  3.Test): ";
    int style = readInt(1, 3);

    Match m(a, b, matchOvers, style);
    m.play();

    cout << "\nInnings played: " << Innings::getTotal() << "\n";
    return 0;
}
