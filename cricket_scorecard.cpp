#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
using namespace std;

const int MAXOVERS = 20;       // most overs allowed in a match
const int MAXB = 30;           // most deliveries stored for one over
const int BALLS_PER_OVER = 6;  // legal balls in one over
const int MAX_WICKETS = 10;    // a team is all out at 10 wickets
const int PLAYERS = 11;        // batsmen in a team
const int BOWLERS = 5;         // bowlers in a team

// ------------------------------------------------------------------
// From CA-1: input function, Over record and over summary
// ------------------------------------------------------------------

// Asks again and again until the user types a number from lo to hi
int readInt(int lo, int hi) {
    int x = 0;
    cin >> x;
    while (cin.fail() || x < lo || x > hi) {
        if (cin.eof())           // input has ended, so stop the program
            exit(0);
        cin.clear();             // remove the error caused by wrong input (like letters)
        cin.ignore(1000, '\n');  // throw away the wrong line
        cout << "Enter " << lo << " to " << hi << ": ";
        cin >> x;
    }
    return x;
}

// Everything about ONE over (still a simple structure, as in CA-1)
struct Over {
    int run[MAXB];    // runs off the bat on each delivery
    int type[MAXB];   // 1 = runs, 2 = wicket, 3 = wide, 4 = no ball
    int balls;        // deliveries stored (wides and no balls included)
    int legal;        // legal balls bowled (over ends at 6)
    int runs;         // total runs in the over (bat runs + extras)
    int wickets;      // wickets in the over
    int extras;       // extra runs (1 for each wide, 1 for each no ball)
};

// Prints one over, for example: Over 1: 1 4 wd nb+2 W 6 0 1 | Runs 16 Wkts 1 Extras 2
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


class Batsman {
private:                  // private data: only the class itself can change it (encapsulation)
    int no;               // batting number 1 to 11
    int runs;             // runs scored
    int balls;            // balls faced
    bool out;             // true when the batsman is dismissed
public:
    Batsman() {           // constructor: runs automatically when the object is created
        no = 0;
        runs = 0;
        balls = 0;
        out = false;
    }

    void setNo(int n) {
        no = n;
    }

    // the batsman faced one ball and scored r runs
    void faceBall(int r, bool wicket) {
        runs = runs + r;
        balls++;
        if (wicket)
            out = true;
    }

    // strike rate = runs scored per 100 balls
    double strikeRate() {
        if (balls == 0)   // avoid dividing by zero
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

    friend bool moreRuns(Batsman a, Batsman b);   // friend function: allowed to read private data
};

// Friend function: true if batsman a scored more runs than batsman b
bool moreRuns(Batsman a, Batsman b) {
    return a.runs > b.runs;
}

// ------------------------------------------------------------------
// Bowler
// ------------------------------------------------------------------
class Bowler {
private:
    int no;               // bowler number 1 to 5
    int balls;            // legal balls bowled
    int runs;             // runs given (bat runs + wides + no balls)
    int wickets;          // wickets taken
public:
    Bowler() {            // constructor
        no = 0;
        balls = 0;
        runs = 0;
        wickets = 0;
    }

    void setNo(int n) {
        no = n;
    }

    // r = runs given on this ball, legalBall = false for a wide or no ball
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

    // economy = runs given per over (6 balls)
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

// ------------------------------------------------------------------
// Stats: totals of an innings, with overloaded operators (CA-3)
// ------------------------------------------------------------------
class Stats {
private:
    int runs, wickets, extras, balls;   // balls = legal balls
public:
    Stats() {                           // constructor 1: all values 0
        runs = 0;
        wickets = 0;
        extras = 0;
        balls = 0;
    }

    Stats(int r, int w, int e, int b) { // constructor 2: same name, different parameters (function overloading)
        runs = r;
        wickets = w;
        extras = e;
        balls = b;
    }

    // operator overloading: s1 + s2 merges the stats of two innings
    Stats operator+(Stats other) {
        Stats sum;
        sum.runs = runs + other.runs;
        sum.wickets = wickets + other.wickets;
        sum.extras = extras + other.extras;
        sum.balls = balls + other.balls;
        return sum;
    }

    // operator overloading: s1 > s2 is true when s1 has more runs
    bool operator>(Stats other) {
        return runs > other.runs;
    }

    int getRuns() { return runs; }
    int getWickets() { return wickets; }

    friend ostream &operator<<(ostream &out, Stats s);   // lets us write: cout << s
};

// operator overloading: prints the stats, for example: 16/1 in 1.0 overs, Extras 2, Run rate 16.00
ostream &operator<<(ostream &out, Stats s) {
    out << s.runs << "/" << s.wickets << " in " << s.balls / BALLS_PER_OVER << "."
        << s.balls % BALLS_PER_OVER << " overs, Extras " << s.extras;
    if (s.balls > 0)
        out << ", Run rate " << fixed << setprecision(2) << s.runs * 6.0 / s.balls;
    return out;
}

// ------------------------------------------------------------------
// Commentary: abstract base class and three derived classes (CA-3)
// ------------------------------------------------------------------

// Abstract class: it has pure virtual functions (= 0), so no object of Commentary can be created.
// Every derived class must write its own version of these functions.
class Commentary {
public:
    virtual ~Commentary() {                    // virtual destructor
        cout << "Commentary destroyed.\n";
    }

    virtual string styleName() = 0;            // pure virtual functions
    virtual string forRuns(int r) = 0;         // r = runs off the bat (0 to 6)
    virtual string forWicket() = 0;
    virtual string forWide() = 0;
    virtual string forNoBall(int r) = 0;       // r = runs off the bat

    // Normal function: chooses the right virtual function for the ball type.
    // Which version runs depends on the object the pointer points to (polymorphism).
    string say(int type, int r) {
        switch (type) {
        case 1:  return forRuns(r);
        case 2:  return forWicket();
        case 3:  return forWide();
        default: return forNoBall(r);
        }
    }
};

// Derived class 1: T20 style, fast and loud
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

// Derived class 2: ODI style, balanced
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

// Derived class 3: Test style, calm and patient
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

// ------------------------------------------------------------------
// Innings  (one team batting)
// ------------------------------------------------------------------
class Innings {
private:
    string team;            // name of the batting team
    int number;             // 1 for the first innings, 2 for the second
    int maxOvers;           // overs in the match
    int target;             // runs needed to win (0 in the first innings)
    Batsman bat[PLAYERS];   // array of objects
    Bowler bowl[BOWLERS];   // array of objects
    Over ov[MAXOVERS];      // every over bowled so far
    int overs;              // overs bowled so far
    int runs, wickets, extras, legal;      // totals of the innings
    int striker, nonStriker, nextIn;       // positions in bat[]
    Commentary *com;                       // points to the commentary object (owned by Match)
    static int totalInnings;               // static member: ONE copy shared by all Innings objects

    void swapStrike() {     // the two batsmen change ends
        int temp = striker;
        striker = nonStriker;
        nonStriker = temp;
    }

public:
    Innings();              // constructor
    ~Innings();             // destructor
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
    Stats getStats() { return Stats(runs, wickets, extras, legal); }   // totals of this innings
    static int getTotal() { return totalInnings; }   // static member function
};

int Innings::totalInnings = 0;   // the static member is created and set to 0 here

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
    striker = 0;         // batsman 1 is on strike
    nonStriker = 1;      // batsman 2 is at the other end
    nextIn = 2;          // batsman 3 comes in next
    com = 0;             // no commentary object yet
    for (int i = 0; i < PLAYERS; i++)
        bat[i].setNo(i + 1);
    for (int i = 0; i < BOWLERS; i++)
        bowl[i].setNo(i + 1);
}

Innings::~Innings() {
    cout << "Innings object destroyed.\n";
}

// Starts the innings: batting team, match overs, target and the commentary object
void Innings::begin(string t, int mo, int tg, Commentary *c) {
    team = t;
    maxOvers = mo;
    target = tg;
    com = c;
    totalInnings++;           // one more innings has started
    number = totalInnings;
}

// The innings ends when all overs are bowled, the team is all out, or the target is reached
bool Innings::finished() {
    if (overs == maxOvers)
        return true;
    if (wickets == MAX_WICKETS)
        return true;
    if (target > 0 && runs >= target)
        return true;
    return false;
}

// Plays one over ball by ball. b = position of the bowler in bowl[] (0 to 4)
void Innings::bowlOver(int b) {
    Over o = {};      // record of this over, every value starts at 0
    cout << "\n--- Over " << overs + 1 << " | Bowler " << b + 1
         << " | On strike: Batsman " << striker + 1
         << ", other end: Batsman " << nonStriker + 1 << " ---\n";

    while (o.legal < BALLS_PER_OVER && !finished()) {
        cout << "Ball " << o.legal + 1 << " (1.Runs 2.Wicket 3.Wide 4.No ball): ";
        int t = readInt(1, 4);        // type of this ball
        int r = 0;                    // runs off the bat
        int e = 0;                    // extra runs (1 for a wide or a no ball)
        bool legalBall = true;        // false for a wide or a no ball
        bool wicket = false;

        switch (t) {
        case 1:
            cout << "Runs (0-6): ";
            r = readInt(0, 6);
            break;
        case 2:
            wicket = true;
            break;
        case 3:                       // wide: 1 extra, not a legal ball
            e = 1;
            legalBall = false;
            break;
        case 4:                       // no ball: 1 extra + bat runs, not a legal ball
            cout << "Runs off bat (0-6): ";
            r = readInt(0, 6);
            e = 1;
            legalBall = false;
            break;
        }

        // commentary: the same call gives a different line for T20, ODI and Test
        cout << "   Commentary: " << com->say(t, r) << "\n";

        // 1. update the batsman and the bowler
        if (t != 3)                   // the striker faces every ball except a wide
            bat[striker].faceBall(r, wicket);
        bowl[b].addBall(r + e, legalBall, wicket);

        // 2. update the over record and the innings totals together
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

        // 3. save the ball for the over summary, only if there is space left
        if (o.balls < MAXB) {
            o.type[o.balls] = t;
            o.run[o.balls] = r;
            o.balls++;
        }

        // 4. who is on strike for the next ball?
        if (wicket) {
            if (wickets < MAX_WICKETS) {   // a new batsman comes in at the striker's end
                striker = nextIn;
                nextIn++;
            }
        } else if (r % 2 == 1) {           // odd runs: the batsmen cross
            swapStrike();
        }
    }

    ov[overs] = o;
    overs++;
    swapStrike();                          // batsmen change ends at the end of an over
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

// Shows only the batsmen who have come in to bat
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

// Finds the highest scorer using the friend function moreRuns()
void Innings::showTopScorer() {
    int best = 0;
    for (int i = 1; i < nextIn; i++)
        if (moreRuns(bat[i], bat[best]))
            best = i;
    cout << "Top scorer - ";
    bat[best].show();
}

// Menu of one innings. Returns true to go on to the next step, false to exit the program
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

// ------------------------------------------------------------------
// Match  (two teams, two innings, one commentary object)
// ------------------------------------------------------------------
class Match {
private:
    string teamA, teamB;
    int overs;
    Commentary *com;           // base-class pointer: points to a T20, ODI or Test commentary object
    Innings first, second;     // objects inside another object
public:
    Match(string a, string b, int ov, int style) {     // constructor with parameters
        teamA = a;
        teamB = b;
        overs = ov;
        if (style == 1)
            com = new T20Commentary();     // a base-class pointer can hold a derived object
        else if (style == 2)
            com = new ODICommentary();
        else
            com = new TestCommentary();
        cout << "\nMatch created: " << teamA << " vs " << teamB << ", " << overs
             << " overs, commentary: " << com->styleName() << "\n";
    }

    ~Match() {                              // destructor
        cout << "Match object destroyed.\n";
        delete com;     // the virtual destructor makes sure the derived destructor runs too
    }

    void play();
    void showResult();
};

void Match::play() {
    first.begin(teamA, overs, 0, com);                    // first innings has no target
    if (!first.play())
        return;
    second.begin(teamB, overs, first.getRuns() + 1, com); // target = first innings runs + 1
    if (!second.play())
        return;
    showResult();
}

void Match::showResult() {
    Stats a = first.getStats();
    Stats b = second.getStats();
    cout << "\n========== RESULT ==========\n";
    cout << teamA << ": " << a << "\n";      // uses the overloaded <<
    cout << teamB << ": " << b << "\n";
    if (b > a)                                // uses the overloaded >
        cout << teamB << " won by " << MAX_WICKETS - b.getWickets() << " wicket(s).\n";
    else if (a > b)
        cout << teamA << " won by " << a.getRuns() - b.getRuns() << " runs.\n";
    else
        cout << "Match tied.\n";
    cout << "Both innings together: " << a + b << "\n";   // uses the overloaded + and <<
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

    Match m(a, b, matchOvers, style);   // creates the Match, which creates its two Innings
    m.play();

    cout << "\nInnings played: " << Innings::getTotal() << "\n";   // static function, no object needed
    return 0;
}
