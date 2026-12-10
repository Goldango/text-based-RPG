#include <iostream>
#include <vector>
#include <algorithm>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <tuple>
#include <string>
#include <map>
#include <set>
#include <memory>
#include <utility>
#include <random>
using namespace std;

// ⫘⫘⫘⫘⫘⫘
// ꒷꒦︶꒷꒦︶ ๋ ࣭ ⭑꒷꒦
// 〢────
// ┆
// ⛉

random_device rd;
mt19937 gen(rd());
uniform_int_distribution<int> dist(0, 100);

void wait(int time)
{
    this_thread::sleep_for(chrono::milliseconds(time));
}

void terminal()
{
    cin.clear(); //
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void failure()
{
    cin.clear();                                         //
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
    cout << "\033[90m{ Error, unacceptable answer }\033[0m" << flush;
    wait(300);
    cout << "\033[2K\033[A\033[2K\r";
    wait(250);
}

void clearScreen()
{
    std::cout << "\033[2J\033[H";
}

string make(string col, string text)
{
    string color;
    if (col == "dred")
    {
        color = "\033[31m";
    }
    if (col == "dgrn")
    {
        color = "\033[32m";
    }
    if (col == "dyel")
    {
        color = "\033[33m";
    }
    if (col == "dblue")
    {
        color = "\033[34m";
    }
    if (col == "dpink")
    {
        color = "\033[35m";
    }
    if (col == "turq")
    {
        color = "\033[36m";
    }
    if (col == "lgry")
    {
        color = "\033[37m";
    }
    if (col == "gry")
    {
        color = "\033[90m";
    }
    if (col == "red")
    {
        color = "\033[91m";
    }
    if (col == "grn")
    {
        color = "\033[92m";
    }
    if (col == "yel")
    {
        color = "\033[93m";
    }
    if (col == "ind")
    {
        color = "\033[94m";
    }
    if (col == "mag")
    {
        color = "\033[95m";
    }
    if (col == "cyn")
    {
        color = "\033[96m";
    }
    return color + text + "\033[0m";
}

bool randChance(float chn)
{
    auto bly = (dist(gen) / 100.0) <= chn;
    return bly;
}

class stats
{
  public:
    string statName;
    int statVal;
    bool isShow;
    int statModif;
    int statGain = 0;

    stats(string sn, int sv, bool is = true, int sm = 0)
        : statName(sn), statVal(sv), isShow(is), statModif(sm) {}

    void print(string edge1, string edge2, bool isGain = false, bool isModif = false, bool isLB = false) // const
    {
        cout << edge1 << ((isLB && statName == "Magic") ? "Faith" : statName) << ": ";

        /*for (int o = 0; o < (17 - (statName.length() + to_string(statVal).length() + to_string(statModif).length() + (isGain ? to_string(statGain).length() + 3 : 0))); o++)
        {
            cout << " ";
        }
        */
        cout << string((17 - (statName.length() + to_string(statVal).length() + to_string(statModif).length() + (isGain ? to_string(statGain).length() + 3 : 0))), ' ');
        cout << statVal;

        if (statModif != 0)
        {
            cout << make("gry", " + ") << make("yel", to_string(statModif));
        }
        else if (isModif)
        {
            cout << "    ";
        }

        if (statGain != 0)
        {
            cout << " + " << make("grn", to_string(statGain));
        }
        else if (isGain)
        {
            cout << make("gry", " + 0");
        }

        cout << " " << edge2 << '\n';
    }
};

class status
{
  public:
    string fName;
    int priority;
    int duration;
    int rate;
    int potency; // count
    int tier;    // amt of char displayed
    int turnCount;
    map<string, int> statChanges;

    status(string n, int p, int d, int r, int po, int t, map<string, int> s)
        : fName(n), priority(p), duration(d), rate(r), turnCount(0), potency(po), tier(t), statChanges(s) {}

    status()
        : fName("blank"), priority(5), duration(0), rate(0), turnCount(0), potency(0), tier(0), statChanges({}) {}
};

// class Space;

map<string, status> statusReg = {
    {"Freezing", status("Freezing", 0, 3, 1, 1, 2, {{"chp", -1}, {"Dexterity", -2}})},

    {"Bleeding", status("Bleeding", 0, 5, 2, 1, 2, {{"chp", -2}})},

    {"Burning", status("Burning", 0, 3, 1, 1, 2, {{"chp", -1}, {"Defense", -1}})},

    {"Poison", status("Poison", 0, 2, 1, 1, 2, {{"chp", -1}, {"Health", -1}})},

    {"Paralyzed", status("Paralyzed", 0, 2, 1, 1, 2, {{"chp", -1}})},

    {"Pierced", status("Pierced", 0, 1, 1, 1, 1, {{"chp", -1}, {"Dexterity", -1}})},

    {"Rammed", status("Rammed", 0, 1, 1, 1, 1, {{"chp", -1}, {"Strength", -1}})},

    {"Slashed", status("Slashed", 0, 2, 1, 1, 1, {{"chp", -2}})},
};

map<string, pair<string, string>> shortStat = {

    {"Freezing", {"FRZ", "Ice"}},

    {"Bleeding", {"BLD", "Bld"}},

    {"Burning", {"BRN", "Fir"}},

    {"Poison", {"PSN", "Psn"}},

    {"Paralyzed", {"PZD", "Ltn"}},

    {"Pierced", {"PI", "Pys"}},

    {"Rammed", {"RA", "Pys"}},

    {"Slashed", {"SL", "Pys"}},
};

map<string, string> elColor = {
    {"Non", "\033[90m"},
    {"Personal", "\033[95m"},
    {"BasicPersonal", "\033[94m"},
    {"TypePersonal", "\033[94m"},
    {"WpnPersonal", "\033[94m"},
    {"Pys", "\033[37m"},
    {"Ice", "\033[96m"},
    {"Ltn", "\033[33m"},
    {"Fir", "\033[91m"},
    {"Psn", "\033[94m"},
    {"Bld", "\033[31m"},
    //{"Hmrg", "\033[31m"}
    {"Hly", "\033[93m"},
    {"Drk", "\033[34m"},
    {"Chg", "\033[96m"},
};

// Holy, Dark, Charge

map<pair<string, string>, string> skDatabase =
    {
        {{"Mag1", "Pys"}, "Mana. Dart"},
        {{"Mag2", "Pys"}, "M. Missile"},
        {{"Mag2", "Ice"}, "Ice shard"},
        {{"Mag2", "Fir"}, "Flare"},
        //{{"Mag3", "Ice"}, "Ice Spear"},
        //{{"Mag3", "Fir"}, "Les. Fireball"},

        {{"War1", "Pys"}, "Slash"},
        {{"War2", "Pys"}, "M. Missile"},
        {{"War2", "Ice"}, "Ice shard"},
};

enum cond
{
    UNIVERSAL,
    OUTSIDE_BATTLE,
    ON_BATTLE_START,
    ON_TURN_START,
    ON_ATTACK,
    ON_DEFEND,
    ON_HIT,
    ON_KILL,
    ON_ALLY_DEATH,
    ON_ENEMY_DEATH,
    RK1
};

class passives
{
  public:
    string pName;
    string pDesc;
    cond pCond;
    map<string, int> statType;
    map<string, float> chanceType;
    // map<string, int> statusType;
    // map<string, float> gainType;

    passives(string pn, string pd, cond pc, map<string, int> st, map<string, float> ct = {}) : pName(pn), pDesc(pd), pCond(pc), statType(st), chanceType(ct) {}

    passives(string pn, string pd, cond pc, map<string, float> ct) : pName(pn), pDesc(pd), pCond(pc), chanceType(ct) {}
};

enum behavior
{
    SINGLE,
    HOR,
    VER,
    PULSE,
    SELF,
    ASINGLE,
    AHOR,
    AVER,
    APULSE
};

class skills
{
  public:
    string skName;
    string skDispName;
    int skPower;
    int skillCd;
    behavior wgtPattern;
    int atkWgt;
    int timer = 0;
    vector<status> sfxInfo;
    string skillType = "Non";
    string skillTypeDisplay = "Non";
    string skillColor = "/033[90m";
    map<string, float> sfxProc;

    skills(string sn, int p, int c, behavior wp = SINGLE, int aw = 1, string skt = "Non", map<string, float> skf = {}) : skName(sn), skDispName(sn), skPower(p), skillCd(c), wgtPattern(wp), atkWgt(aw), skillType(skt), sfxProc(skf)
    {
        for (const auto &[statusName, procChance] : sfxProc)
        {
            if (statusReg.count(statusName))
            {
                sfxInfo.push_back(statusReg[statusName]);
            }
            else
            {
                throw statusName;
            }
        }
        if (skillType != "Personal")
        {
            skillColor = elColor.at(skillType);
        }
    }

    skills() : skName("blank"), skPower(0), skillCd(0) {}

    // virtual void desc() = 0;

    /*virtual bool targetReq() const
    {
        return false;
    }*/

    // virtual ~skills() {}
};

set<pair<string, pair<int, int>>> Windex = {};
set<pair<string, pair<int, int>>> Aindex = {};
set<pair<string, pair<int, int>>> Sindex = {};

string findIndex(string base, char type)
{
    set<pair<string, pair<int, int>>> *list;
    string ty = "";
    switch (type)
    {
    case 'w':
        list = &Windex;
        ty = "W";
        break;

    case 'a':
        list = &Aindex;
        ty = "A";
        break;

    case 's':
        list = &Sindex;
        ty = "S";
        break;

    default:
        throw(type);
    }

    for (int i = 0; i < 26; i++)
    {
        for (int j = 0; j < 100; j++)
        {
            if (list->find({base, {i, j}}) == list->end())
            {
                string alp = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
                list->insert({base, {i, j}});
                string ji = to_string(j);
                if (to_string(j).length() == 1)
                {
                    ji = "0" + ji;
                }
                return (base + ty + (alp[i] + ji));
                break;
            }
        }
    }
};

class item
{
  private:
    string itemName;
    string itemDesc;
    string itemRarity;
    string itemCond;
    string code;

  public:
    item(string in, string id, string ir, string ic)
        : itemName(in), itemDesc(id), itemRarity(ir), itemCond(ic) {}

    bool isCopy = false;

    string getiName()
    {
        return itemName;
    }

    int getinLength()
    {
        return itemName.length();
    }

    string getiDesc()
    {
        return itemDesc;
    }

    string getiRarity()
    {
        return itemRarity;
    }

    string getiCond()
    {
        return itemCond;
    }

    void setCode(string ans)
    {
        code = ans;
    }

    string getiCode()
    {
        return code;
    }

    ~item() {}
};

class itemEqp : public item
{
  protected:
    pair<string, vector<string>> location;
    map<string, int> statFx;

  public:
    itemEqp(string in, string id, string ir, string ic, pair<string, vector<string>> loc, map<string, int> sf)
        : item(in, id, ir, ic), location(loc), statFx(sf)

    {
    }

    pair<string, vector<string>> getiLoc()
    {
        return location;
    }
    // loc.first is for the main slot and the vector are for the copies

    map<string, int> getiSfx()
    {
        return statFx;
    }

    void changeF(string a)
    {
        location.first = a;
    }

    void changeS(int a)
    {
        location.second[a] = "x";
    }
    // to check if its equipped

    void changeS(vector<string> a)
    {
        location.second = a;
    }
};

class itemWpn : public itemEqp
{
  private:
  public:
    itemWpn(string in, string id, string ir, string ic, pair<string, vector<string>> loc, map<string, int> sf = {})
        : itemEqp(in, id, ir, ic, loc, sf)
    {
        string rar, cond;
        rar = getiRarity()[0];
        cond = getiCond()[0];
        setCode(findIndex((rar + cond), 'w'));
    }
};

class itemAcc : public itemEqp
{
  private:
  public:
    itemAcc(string in, string id, string ir, string ic, pair<string, vector<string>> loc, map<string, int> sf = {})
        : itemEqp(in, id, ir, ic, loc, sf)
    {
        string rar, cond;
        rar = getiRarity()[0];
        cond = getiCond()[0];
        setCode(findIndex((rar + cond), 'a'));
    }
};

class itemCons : public item
{
  private:
    int stacks;

  public:
    itemCons(string in, string id, string ir, string ic)
        : item(in, id, ir, ic)
    {
    }
};

class itemCurr : public item
{
  private:
    int stacks;

  public:
    itemCurr(string in, string id, int st)
        : item(in, id, "Rare", "Great"), stacks(st)
    {
    }
};

class itemCopy : public item
{
  private:
    string code;
    // string color = "\033[90m";

  public:
    itemCopy(shared_ptr<itemEqp> th) : item(th->getiName(), th->getiDesc(), th->getiRarity(), th->getiCond())
    {
        code = th->getiCode();
        isCopy = true;
    }
};

/*class stoneskills : public skills
{
  protected:
    int target;

  public:
    stoneskills(string sn, int p, int c, int aw = 1, int tgt = -1, map<string, float> skf = {}, string skt = "Pys") : skills(sn, p, c, aw, skf, skt)
    {
        target = tgt;
    }

    void desc() override
    {
    }
};*/

// skill name, power, cooldown, weight type, attack weight, skill effects, skill type

/*class riverskills : public skills
{
  public:
    riverskills(string sn, int p, int cd, behavior wp = SINGLE, int aw = 1, string skt = "Pys", map<string, float> skf = {})
        : skills(sn, p, cd, wp, aw, skt, skf) {}

    bool targetReq() const override
    {
        return true;
    }

    void desc() override
    {
    }
};*/

enum purpose
{
    EQUIP,
    FINDW,
    UNEQUIP,
    GETPASSIVE,
};

/*
fi Finger
na Nail
han Hand
wr Wrist
fa Forearm
el Elbow
har Hindarm
sh Shoulder
*/

class bodyPart
{
  protected:
    string bKind;

  public:
    bodyPart(string b) : bKind(b)
    {
    }

    string givebKind()
    {
        return bKind;
    }

    void query(shared_ptr<itemEqp> &que, purpose type, string a, shared_ptr<item> &x, string b, shared_ptr<item> &y)
    {
        if (type == EQUIP)
        {
            if ((que->getiLoc().first == a) && (x == nullptr))
            {
                x = que;
                // cout << "endresultof" << a << ": " << que->getiName() << " ";
                que->changeF("x");
                return;
            }
            else if ((que->getiLoc().first == b) && (y == nullptr))
            {
                y = que;
                // cout << "endresultof" << b << ": " << que->getiName() << " ";
                que->changeF("x");
                return;
            }

            for (int i = 0; i < que->getiLoc().second.size(); i++)
            {
                if ((que->getiLoc().second[i] == a) && (x == nullptr))
                {
                    x = make_shared<itemCopy>(que);
                    // cout << "massresultof" << a << ": " << que->getiName() << " ";
                    que->changeS(i);
                    return;
                }
                else if ((que->getiLoc().second[i] == b) && (y == nullptr))
                {
                    y = make_shared<itemCopy>(que);
                    // cout << "massresultof" << b << ": " << que->getiName() << " ";
                    que->changeS(i);
                    return;
                }
            }
            //
        }
    }

    virtual void Itemquery(shared_ptr<itemEqp> &que) = 0;

    virtual ~bodyPart() = default;
};

class finger : public bodyPart
{
  protected:
    string type;
    shared_ptr<item> Finger;
    shared_ptr<item> Nail;

  public:
    finger(string b, string t) : bodyPart(b), type(t)
    {
    }

    string giveType()
    {
        return type;
    }

    void Itemquery(shared_ptr<itemEqp> &que) override
    {
        query(que, EQUIP, "fi", Finger, "na", Nail);
    }
};

class hand : public bodyPart
{
  protected:
    string type; // ex left/right;
    vector<finger> digits;
    shared_ptr<item> Hand;
    shared_ptr<item> Wrist;

  public:
    hand(string b, string t, vector<finger> dg = {}) : bodyPart(b), type(t)
    {
        digits = {{b, "Thumb"}, {b, "Index"}, {b, "Middle"}, {b, "Ring"}, {b, "Pinky"}};

        if (!dg.empty())
        {
            digits = dg;
        }
    }

    string giveType()
    {
        return type;
    }

    void Itemquery(shared_ptr<itemEqp> &que) override
    {
        query(que, EQUIP, "han", Hand, "wr", Wrist);

        for (auto &h : digits)
        {
            h.Itemquery(que);
        }
    }
};

class foreArm : public bodyPart
{
  protected:
    string type; // ex left/right;
    vector<hand> palms;
    shared_ptr<item> ForeArm;
    shared_ptr<item> Elbow;

  public:
    foreArm(string b, string t, vector<hand> pm = {}) : bodyPart(b), type(t)
    {
        palms = {{b, t}};
        if (!pm.empty())
        {
            palms = pm;
        }
    }

    string giveType()
    {
        return type;
    }

    void Itemquery(shared_ptr<itemEqp> &que) override
    {
        query(que, EQUIP, "fa", ForeArm, "el", Elbow);

        for (auto &h : palms)
        {
            h.Itemquery(que);
        }
    }
};

class hindArm : public bodyPart
{
  protected:
    string type; // ex left/right;
    vector<foreArm> flower;
    shared_ptr<item> HindArm;
    shared_ptr<item> Shoulder;

  public:
    hindArm(string b, string t, vector<foreArm> fl = {}) : bodyPart(b), type(t)
    {
        flower = {{b, t}};
        if (!fl.empty())
        {
            flower = fl;
        }
    }

    string giveType()
    {
        return type;
    }

    void Itemquery(shared_ptr<itemEqp> &que) override
    {
        query(que, EQUIP, "har", HindArm, "sh", Shoulder);

        // cout << "endresultof" << type << ":" << HindArm->getiName() << " ";

        for (auto &g : flower)
        {
            g.Itemquery(que);
        }
    }
};

void printCentered(const string &left, const string &right, const string &text, int width, const string &prefix = "")
{
    int padding = max(0, (width - (int)text.size()) / 2);
    bool sameParity = ((width % 2) == (text.size() % 2));

    cout << "\n"
         << prefix
         << string(padding + 1, ' ') // left padding
         << left << " " << text << " " << right
         << string(max(0, (sameParity ? padding + 1 : padding + 2)), ' '); // right padding
}

void printBox(const string &name, const string &type, const string &rarity, const string &prefix = "")
{
    int width = max({(int)name.size(), (int)type.size(), (int)rarity.size()});
    int top = width + 6;
    int bot = top - 2;
    cout << prefix << string(top, '_') << "\n"
         << prefix << " " << string(bot, '-');

    printCentered("{", "}", name, width, prefix);
    printCentered("|", "|", type, width, prefix);
    printCentered("=", "=", rarity, width, prefix);
}

void printLine(const string &n1, const string &t1, const string &r1,
               const string &n2 = "", const string &t2 = "", const string &r2 = "")
{
    // First box
    printBox(n1, t1, r1);

    // Second box (if provided)
    if (!n2.empty())
    {
        int width = max({(int)n2.size(), (int)t2.size(), (int)r2.size()});
        int top = width + 6;
        int bot = top - 2;

        string moveRight = "\033[" + to_string(max({(int)n1.size(), (int)t1.size(), (int)r1.size()}) + 8) + "C";

        // Move up to align with first box
        for (int i = 0; i < 4; i++)
            cout << "\033[A";

        cout << "  " << string(top, '_') << "\n"
             << moveRight << " " << string(bot, '-');

        printCentered("{", "}", n2, width, moveRight);
        printCentered("|", "|", t2, width, moveRight);
        printCentered("=", "=", r2, width, moveRight);
    }
    cout << "\n";
}

vector<shared_ptr<skills>> skillPool;

class Space
{
  protected:
    string cName;
    string magicType;
    vector<shared_ptr<skills>> cSkills;
    vector<stats> cStats;
    vector<status> sfx;
    vector<shared_ptr<bodyPart>> limbs;
    vector<shared_ptr<passives>> cPassives;
    vector<item> perInv;

  public:
    Space(string n, vector<stats> statList = {}) : cName(n), cStats(statList)
    {
        // skillPath();
        // checkLevel();
    }

    Space() : cName("blank"), cStats({})
    {
    }

    stats *findStat(string query)
    {
        for (auto &s : cStats)
        {
            if (s.statName == query)
            {
                return &s;
                break;
            }
            else if (s.statName == "Faith" && query == "Magic")
            {
                return &s;
                break;
            }
        }
    }

    shared_ptr<skills> findSkill(int query)
    {
        return cSkills[query];
    }

    shared_ptr<passives> findPassive(string query)
    {
        for (auto &p : cPassives)
        {
            if (p->pName == query)
            {
                return p;
                break;
            }
        }
    }

    void addSkill(shared_ptr<skills> sk)
    {
        bool should = true;
        for (auto &g : cSkills)
        {
            if (g->skName == sk->skName)
            {
                should = false;
            }
        }
        if (should)
        {
            if (sk->skillType == "Personal" || sk->skillType == "BasicPersonal" || sk->skillType == "TypePersonal")
            {
                sk->skillTypeDisplay = magicType;
                sk->skillColor = elColor.at(magicType);
            }

            else
            {
                sk->skillTypeDisplay = sk->skillType;
            }

            cSkills.push_back(move(sk));
        }
    }

    void addStat(stats &st)
    {
        cStats.push_back(st);
    }

    void addStatus(status &sts)
    {
        bool shouldDo = true;
        for (auto &g : sfx)
        {
            if (g.fName == sts.fName)
            {
                cout << "~ " << cName << "'s " << sts.fName << " effect has intensified!\n";

                g.potency += sts.potency;
                shouldDo = false;
            }
        }
        if (shouldDo)
        {
            cout << "~ " << cName << " is now " << sts.fName << "\n";
            sfx.push_back(sts);
        }
        wait(500);
    }

    void addLimbs(vector<shared_ptr<bodyPart>> gr)
    {
        for (auto &g : gr)
        {
            limbs.push_back(move(g));
        }
    }

    void addPassive(shared_ptr<passives> pa)
    {
        cPassives.push_back(move(pa));
    }

    void showLimbs()
    {
        for (auto &g : limbs)
        {
            cout << g->givebKind() << " ";
        }
    }

    // virtual void setInv(vector<item> it) = 0;

    void showSkill()
    {
        cout << "\n⟨ Skill list ⟩\n";
        for (int i = 0; i < cSkills.size(); i++)
        {
            cout << "    «" << i + 1 << "» ";
            int cooldown = cSkills[i]->skillCd - 1;
            string grey = "\033[0m", color = cSkills[i]->skillColor; //, sName = cSkills[i]->skName;
            bool isShow = true;

            if (cSkills[i]->timer != 0)
            {
                grey = "\033[90m";
                cooldown = cSkills[i]->timer;
                color = "\033[90m";
            }

            if (cSkills[i]->skillType == "BasicPersonal")
            {
                cSkills[i]->skDispName = "missing";
            }

            else if (cSkills[i]->skillType == "Personal")
            {
                cSkills[i]->skDispName = skDatabase.at({cSkills[i]->skName, cSkills[i]->skillTypeDisplay});
            }

            cout << grey << cSkills[i]->skDispName << (isShow ? color + " (" + cSkills[i]->skillTypeDisplay[0] + ")" + grey : "") << " ⌊" << cooldown << "⌉ \033[0m";

            // cout << cSkills[i]->skName << " ⌊" << cSkills[i]->skillCd - 1 << "⌉ ";

            cout << "\n";
            wait(200);
        }
    }

    void showStat()
    {
        // const auto &single = cStats;
        cout << "\n⟨ Stat list ⟩\n";
        bool isGain = false;
        bool isModif = false;
        for (auto &c : cStats)
        {
            if (c.statGain != 0)
            {
                isGain = true;
            }
            if (c.statModif != 0)
            {
                isModif = true;
            }
        }

        auto stop = cStats.end();
        for (auto it = cStats.end() - 1; it != cStats.begin();)
        {
            --it;
            if (it->isShow)
            {
                stop = ++it;
                break;
            }
        }

        for (auto it = cStats.begin(); it != stop; ++it)
        {
            string left = "| ", right = "| ";

            if (it == cStats.begin())
            {
                left = "┏ ";
                right = "┓";
            }
            else if (it == stop - 1)
            {
                left = "┗ ";
                right = "┛";
            }
            if (it->isShow)
            {
                it->print(left, right, isGain, isModif /*, (cName == "Lost Believer")*/);
                wait(200);
            }
            it->statVal += it->statGain;
            it->statGain = 0;
        }
    }

    string getName()
    {
        return cName;
    }
    int getSSize()
    {
        return cSkills.size();
    }

    void setCD(int skN)
    {
        cSkills[skN]->timer = cSkills[skN]->skillCd;
    }
    void countdown()
    {
        for (auto sk : cSkills)
            if (sk->timer > 0)
            {
                sk->timer--;
            }
    }

    bool isOnCD(int skillno)
    {
        if (cSkills[skillno]->timer != 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    void resetAllCD()
    {
        for (auto sk : cSkills)
        {
            sk->timer = 0;
        }
    }

    int calcDmg(int skN, int counter = 0)
    {
        int st;
        if (findStat("Strength")->statVal > findStat("Magic")->statVal)
        {
            st = findStat("Strength")->statVal + findStat("Strength")->statModif;
        }
        else
        {
            st = findStat("Magic")->statVal + findStat("Magic")->statModif;
        }

        string sName = cSkills[skN]->skName;

        if (cSkills[skN]->skillType == "Personal")
        {
            sName = skDatabase.at({cSkills[skN]->skName, cSkills[skN]->skillTypeDisplay});
        }

        cout << "\n~ " << cName << " has used \033[4;37m" << sName << "\033[0m";

        if (counter > 1)
            cout << " ⌊x" << counter << "⌉";

        cout << "\n";
        wait(500);
        return (cSkills[skN]->skPower * (st / 4));
    }

    void takeDmg(int amt, string type = "")
    {
        bool zStart = false;
        if (amt == 0)
        {
            zStart = true;
        }
        amt -= (findStat("Defense")->statVal + findStat("Defense")->statModif) / 5;
        if (amt < 0)
        {
            amt = 0;
        }

        findStat("chp")->statVal -= amt;
        cout << "~ " << cName << " has ";

        if (zStart)
        {
            cout << "been\033[1;30m unaffected\033[0m";
        }
        else if (amt == 0)
        {
            cout << "\033[1;36mdeflected\033[0m the attack";
        }
        else
        {
            cout << "taken \033[1;31m" << abs(amt) << "\033[0m" << type << (amt > 0 ? " damage" : " \033[1;32mhealing\033[0m");
        }
        cout << "\n";
        wait(500);
    }

    void processStatus()
    {
        // sort by priority ascending
        sort(sfx.begin(), sfx.end(),
             [](const status &a, const status &b)
             {
                 return a.priority <= b.priority;
             });

        for (auto it = sfx.begin(); it != sfx.end();)
        {
            it->turnCount++;
            if ((it->turnCount % it->rate) == 0)
            {
                // apply stat changes
                // for every statchange
                for (const auto &[name, val] : it->statChanges)
                {
                    // check stats if matches
                    if (name == "chp")
                    {
                        findStat(name)->statVal += val;
                    }
                    else
                    {
                        findStat(name)->statModif += val;
                    }
                }

                cout << "\n~ " << cName << " is ";
                // int count = it->statChanges.size();
                vector<string> answer = {};

                if (it->statChanges.find("chp") != it->statChanges.end())
                {
                    answer.push_back((it->statChanges.at("chp") < 0 ? "Hurt, " : "Healed, "));
                }

                if (it->statChanges.find("Defense") != it->statChanges.end())
                {
                    answer.push_back((it->statChanges.at("Defense") < 0 ? "Softened, " : "Hardened, "));
                }

                if (it->statChanges.find("Strength") != it->statChanges.end())
                {
                    answer.push_back((it->statChanges.at("Strength") < 0 ? "Weakened, " : "Empowered, "));
                }

                if (it->statChanges.find("Dexterity") != it->statChanges.end())
                {
                    answer.push_back((it->statChanges.at("Dexterity") < 0 ? "Slowed, " : "Hastened, "));
                }
                for (auto &f : answer)
                {
                    if ((f == answer[answer.size() - 1]) && (answer.size() > 1))
                    {
                        cout << "and ";
                    }
                    cout << f;
                }

                cout << "by " << it->fName << flush;
                wait(500);
            }

            it->duration--;
            if (it->duration <= 0)
            {
                cout << "\n";
                wait(500);
                cout << "~ " << it->fName << " has worn off\n";

                for (const auto &[name, val] : it->statChanges)
                {
                    if (name != "chp")
                    {
                        findStat(name)->statModif -= ((it->turnCount / it->rate) * val);

                        int mhp = findStat("Health")->statVal + findStat("Health")->statModif;
                        if ((name == "Health") && (findStat("chp")->statVal > mhp))
                        {
                            findStat("chp")->statVal = mhp;
                        }
                    }
                }

                it = sfx.erase(it);
                wait(300);
            }
            else
            {
                ++it;
            }
        }
    }

    void clearSfx()
    {
        sfx.clear();
    }

    vector<status> rollSfx(int skill)
    {
        vector<status> result;

        // cout << cSkills[skill]->skName;
        // cout << cSkills[skill]->sfxProc.size();
        // status from skills, weapons, stats, -relics- not passive
        for (const auto &[skName, chance] : cSkills[skill]->sfxProc)
        {
            if (randChance(chance))
            {
                for (auto &g : cSkills[skill]->sfxInfo)
                {
                    if (g.fName == skName)
                    {
                        result.push_back(g);
                    }
                }
            }
        }

        return result;
    }

    virtual void display() = 0;
};

struct gains
{
    string gName;
    int gGain;
};
struct gainRate
{
    string grName;
    float grChance;
};

vector<shared_ptr<item>> globaInv;

// subclass
class Player : public Space
{
  private:
    vector<shared_ptr<item>> perInv;
    vector<gainRate> gRate =
        {
            {"Strength", 0.3},
            {"Magic", 0.3},
            {"Defense", 0.15},
            {"Dexterity", 0.25},
            {"Luck", 0.15},
            {"Health", 0.2},
    };

  public:
    int gainLevelsAmt = 0;

    auto *findGains(string query)
    {
        for (auto &s : gRate)
        {
            if (s.grName == query)
            {
                return &s;
                break;
            }
        }
        throw query;
    }
    // skills(string sn, int p, int c, behavior wp = SINGLE, int aw = 1, map<string, float> skf = {}, string skt = "Non") :
    // skName(sn), skDispName(sn), skPower(p), skillCd(c), atkWgt(aw), skillType(skt), sfxProc(skf)

    void skillPath()
    {
        // skilllist
        if (cName == "Rust Knight")
        {
            map<string, float> a = {{"Rammed", 0.2}};
            map<string, float> b = {{"Rammed", 0.3}, {"Bleeding", 0.2}};
            map<string, float> c = {{"Rammed", 1.0}};
            map<string, float> d = {{"Paralyzed", 0.9}};
            map<string, float> e = {{"Rammed", 1.0}, {"Bleeding", 0.999}};

            skillPool.push_back(make_shared<skills>("Bash", 2, 1, SINGLE, 1, "Pys", a /*, "WeapPersonal"*/));
            skillPool.push_back(make_shared<skills>("Power Swing", 4, 3, HOR, 2, "Pys", b));
            skillPool.push_back(make_shared<skills>("Charge", 5, 2, VER, 2, "Pys", c));
            /*skillPool.push_back(make_shared<skills>("Roar", 0, 2, HOR, 2, "Pys", d));
            skillPool.push_back(make_shared<skills>("Rage", 0, 2, SELF, 1, "Pys", 0));*/

            findGains("Strength")->grChance += 0.5;
            findGains("Health")->grChance += 0.2;
            findGains("Magic")->grChance -= 0.2;
            findStat("Aggravation")->statVal += 5;
            magicType = "Non";

            addPassive(make_shared<passives>("Beefy", "Gain +5 Health and +2 Defense", UNIVERSAL, map<string, int>{{"Health", 5}, {"Defense", 2}}));

            /*string pName;
    string pDesc;
    cond pCond;
    map<string, int> statType;
    map<string, float> chanceType;*/
            addLimbs(vector<shared_ptr<bodyPart>>{make_shared<hindArm>("Human", "Right"),
                                                  make_shared<hindArm>("Human", "Left")});
        }

        else if (cName == "Lost Believer")
        {
            map<string, float> a = {{"Pierced", 0.3}};
            map<string, float> b = {{"Freezing", 0.6}, {"Bleeding", 0.15}};
            map<string, float> c = {{"Burning", 0.1}, {"Paralyzed", 0.7}};

            skillPool.push_back(make_shared<skills>("Missile", 2, 1, SINGLE, 1, "TypePersonal", a));
            skillPool.push_back(make_shared<skills>("Lightning", 3, 1, HOR, 3, "Ltn", c));
            skillPool.push_back(make_shared<skills>("Conduit", 1, 1, PULSE, 3, "Ltn", c));
            skillPool.push_back(make_shared<skills>("Icicle", 4, 2, SINGLE, 1, "Ice", b));
            skillPool.push_back(make_shared<skills>("Mag2", 0, 1, SINGLE, 1, "Personal", b));
            skillPool.push_back(make_shared<skills>("Curse: Slow", 2, 2, SINGLE, 4, "Drk"));
            skillPool.push_back(make_shared<skills>("Mana Refund", 0, 2, SELF, 1, "Non"));

            findGains("Magic")->grChance += 0.5;
            findGains("Strength")->grChance -= 0.2;
            findGains("Defense")->grChance -= 0.1;
            findStat("Aggravation")->statVal -= 2;
            magicType = "Fir";

            /*
            addStatus(statusReg.at("Bleeding"));
            addStatus(statusReg.at("Paralyzed"));
            addStatus(statusReg.at("Paralyzed"));
            addStatus(statusReg.at("Burning"));*/

            findStat("Magic")->statName = "Faith";
            addLimbs(vector<shared_ptr<bodyPart>>{make_shared<hindArm>("Human", "Right"),
                                                  make_shared<hindArm>("Human", "Left")});
        }
    }

    vector<stats> basic = {
        stats("Strength", 0),
        stats("Magic", 0),
        stats("Energy", 0),
        stats("Defense", 0),
        stats("Dexterity", 0),
        stats("Luck", 0),
        stats("Health", -1),
        stats("lvl", 0, false, 0),
        stats("EXP", 0, false, 0),
        stats("chp", -1, false, 0),
        stats("cen", 0, false, 0),
        stats("Exp Gain", 0),
        stats("Dmg taken", 0),
        stats("Aggravation", 10),
        stats("Lifesteal", 0),
        stats("Life onkill", 0),
        stats("PDamage", 0),
        stats("MDamage", 0),
        stats("Energy cost", 0),
        stats("Damage", 0)};
    // add true damage someday :pray:

    Player() : Space("blankply", {})
    {
        // Space("blankply", {});
    }

    Player(string n, vector<stats> sl) : Space(n)

    {
        // for (auto &h : basic)
        //         {
        //             for (auto &g : statList)
        //             {
        //                 if (findStat(h.statName)->statName == g.statName)
        //                 {
        //                     findStat(h.statName)->statVal = g.statVal;
        //                 }
        //             }

        for (auto &h : basic)
        {
            bool cont = false;
            for (auto &g : sl)
            {
                if (g.statName == h.statName)
                {
                    h.statVal = g.statVal;
                    cont = true;
                    break;
                }
            }
            if (cont)
            {
                continue;
            }
            h.isShow = false;
        }

        cStats = basic;

        skillPath();
        addSkill(skillPool[0]);
        addSkill(skillPool[1]);
        addSkill(skillPool[2]);

        for (auto &g : cSkills)
        {
            if (g->skillType == "Personal" || g->skillType == "BasicPersonal" || g->skillType == "TypePersonal")
            {
                g->skillTypeDisplay = magicType;
                g->skillColor = elColor.at(magicType);
            }
            else
            {
                g->skillTypeDisplay = g->skillType;
            }
        }
    }

    void addItem(shared_ptr<item> it)
    {
        if (!it->isCopy)
        {
            perInv.push_back((it));
        }
        globaInv.push_back(move(it));
    }

    // get itemtype, figure out where
    void equipItem(shared_ptr<itemEqp> thing)
    {
        bool isExist = false;
        for (auto &g : globaInv)
        {
            if (g->getiCode() == thing->getiCode())
            {
                isExist = true;
                break;
            }
        }

        if (!isExist)
        {
            throw thing;
        }

        else
        {
            addItem(make_shared<itemCopy>(thing));

            string gh = thing->getiLoc().first;
            vector<string> hi = thing->getiLoc().second;

            for (auto &h : limbs)
            {
                h->Itemquery(thing);
            }

            thing->changeF(gh);
            thing->changeS(hi);

            // statchanges
            for (const auto &[name, val] : thing->getiSfx())
            {
                if (name == "chp")
                {
                    findStat(name)->statVal += val;
                }
                else
                {
                    findStat(name)->statModif += val;
                    // cout << name << val << " " << findStat(name)->statModif;
                }
            }

            globaInv.erase(
                remove(globaInv.begin(), globaInv.end(), thing),
                globaInv.end());
        }
    }

    void unequipItem(shared_ptr<itemEqp> thing)
    {
    }

    /*void setInv (vector<item> it) override
    {
        perInv = it;
    }*/

    void showInv()
    {
        int max = 14;
        for (auto &g : perInv)
        {
            if (g->getinLength() > max)
            {
                max = g->getinLength();
            }
        }

        cout << "\n║ Inventory"
             << string(max - 6, ' ')
             << "║\n";

        for (auto &g : perInv)
        {
            cout << "| + ";

            /*if (g->isCopy)
            {
                cout << make("gry", g->getiName());
            }
            else
            {
                cout << g->getiName();
            }*/

            cout << g->getiName();
            cout
                << string(max - g->getinLength(), ' ')
                << " |\n";
            wait(200);
        }
    }

    void
    display() override
    {
        int ych = findStat("chp")->statVal,
            ymh = findStat("Health")->statVal + findStat("Health")->statModif,
            ymen = findStat("Energy")->statVal,
            ycen = findStat("cen")->statVal;

        cout << "\n┏ HP: " << make("red", to_string(ych)) << make("gry", " / ") << make("gry", to_string(ymh)) << "  ";

        cout << "EN: " << make("cyn", to_string(ycen)) << make("gry", "/") << make("gry", to_string(ymen));

        cout << "   Lvl. " << findStat("lvl")->statVal << " " << (magicType != "Non" ? elColor.at(magicType) + magicType : "") << "\033[0m ";
        for (int i = 0; i < 4; i++)
            cout << cName[i];

        int a = to_string(ych).length(),
            b = to_string(ymh).length(),
            c = to_string(ymen).length(),
            d = to_string(ycen).length(),
            e = to_string(findStat("lvl")->statVal).length(),
            f = (magicType != "Non" ? magicType.length() : 0);

        // for (int o = 0; o < (14 - (a + b + c + d + e + f + ycen)); o++)
        //         {
        //             cout << " ";
        //         }

        cout << string((14 - (a + b + c + d + e + f + ycen)), ' ');

        cout << "┓\n";
        cout << "| [";

        float bar = round(static_cast<float>(ych) / ymh * 10);
        for (int o = 0; o < 10; o++)
        {
            if (o == bar - 1)
            {
                cout << make("red", "ঌ");
            }
            else if (o < bar)
            {
                cout << make("red", "–");
            }
            else
            {
                cout << " ";
            }
        }
        cout << "\033[0m] [";

        for (int i = 0; i < 5; i++)
        {
            if (i < ycen)
            {
                cout << make("cyn", "!");
            }
            else
            {
                cout << make("gry", "!");
            }
        }
        cout << "] ";

        if (sfx.size() == 0)
        {
            cout << string(18, ' ') << "|";
        }

        int max = 18;
        for (auto &gh : sfx)
        {
            int total = (3 + shortStat.at(gh.fName).first.length() + to_string(gh.duration).length() + to_string(gh.potency).length());
            // cout << total;

            if ((max - total) >= 0)
            {
                max -= total;
                // cout << max;
            }
            else
            {
                cout << string(max, ' ') << "|\n| ";
                max = (39 - total);
            }

            cout << "[" << gh.duration << elColor.at(shortStat.at(gh.fName).second) << shortStat.at(gh.fName).first << "\033[0m" << gh.potency << "] ";

            if (&gh == &sfx.back())
            {
                cout << string(max, ' ') << "|";
            }
        }

        cout << "\n┗     «F»ight    «I»tem    «S»trategy    ┛\n";
    }

    void changeMagic(string element)
    {
        magicType = element;
        for (auto &g : cSkills)
        {
            if (g->skillType == "Personal" || g->skillType == "BasicPersonal" || g->skillType == "TypePersonal")
            {
                g->skillTypeDisplay = magicType;
                g->skillColor = elColor.at(magicType);
            }
            else
            {
                g->skillTypeDisplay = g->skillType;
            }
        }
    }
    
    void levelUp()
    {
        // vector<gains> gain;
        for (; gainLevelsAmt > 0; gainLevelsAmt--)
        {
            findStat("Health")->statGain += 1;

            for (auto &g : gRate)
            {
                if (randChance(g.grChance))
                {
                    findStat(g.grName)->statGain += (randChance(0.66) ? 1 : 2);
                }
            }
            cout << "\n";
        }

        bool isGain = false;
        for (auto &c : cStats)
        {
            if (c.statGain != 0)
            {
                isGain = true;
            }
        }
        if (isGain)
        {
            showStat();
            cout << "\n";
        }

        findStat("chp")->statVal = findStat("Health")->statVal;

        wait(1100);
    }
    
    
    void checkLevel()
    {
        auto lev = findStat("lvl");
        int cap;
        bool lvlUp = false;
        do
        {
            bool should = true;
            switch (lev->statVal)
            {
            case 2:
                for (auto &f : cSkills)
                {
                    if (f == skillPool[1])
                    {
                        should = false;
                    }
                }
                if (should)
                {
                    cout << "\n~ " << cName << " has learned " << skillPool[1]->skName;
                    addSkill(skillPool[1]);
                }
                break;
            case 5:
                // addSkill((skillPool[2]));
                break;
            case 7:

                break;
            case 10:

                break;
            case 15:

                break;
            case 20:

                break;
            }

            if (lev->statVal <= 10)
            {
                cap = (lev->statVal * 5);
            }
            else
            {
                cap = 1.5 * pow(lev->statVal, 1.7);
            }

            if (findStat("EXP")->statVal >= cap)
            {
                findStat("EXP")->statVal -= cap;
                findStat("lvl")->statVal += 1;
                gainLevelsAmt++;
                lvlUp = true;
            }
            else
            {
                break;
            }
        } while (1);

        if (lvlUp)
        {
            cout << "\n~ " << cName << make("yel", " has leveled up!") << "\n";
        }
    }

    Player joinParty()
    {
        // return Player(n,sl);
        return *this;
    }
};

class Monster : public Space
{
  private:
  public:
    Monster(string n,
            vector<stats> statList, vector<shared_ptr<skills>> skillList) : Space(n, statList)
    {
        // string g = "\033[95m" + n + "\033[0m";
        for (auto b : skillList)
        {
            cSkills.push_back(move(b));
        }
        cStats.push_back(stats("Cost", 1));
        cStats.push_back(stats("Energy", 1));
        cStats.push_back(stats("cen", 1, false, 0));
    }

    Monster() : Space("blankmon", {})
    {
    }

    void display() override {}

    /*void addDrop(item &it)
    {
        lootTable.push_back(it);
    }

    void setInv(vector<item> &it) override
    {
        perInv = it;
    }*/
};

class cubicle
{
  private:
    shared_ptr<Space> worker;

  public:
    cubicle(shared_ptr<Space> w) : worker(w) {}

    shared_ptr<Space> getWorker()
    {
        return worker;
    }
};

vector<Player> Human;
vector<Monster> Enemy;
vector<cubicle> Office;

void showMon()
{
    cout << "\n⟨ Enemy list ⟩\n";
    for (int i = 0; i < Enemy.size(); i++)
    {
        float current = Enemy[i].findStat("chp")->statVal, max = Enemy[i].findStat("Health")->statVal;
        float per = (current / max) * 100;
        int perc = per;
        cout << "    «" << i + 1 << "» "
             << "" << Enemy[i].getName() << " [" << perc << "% ■]\n";
        wait(200);
    }
}

void KTD()
{
    for (auto d = Enemy.begin(); d != Enemy.end();)
    {
        if (d->findStat("chp")->statVal <= 0)
        {
            wait(800);
            Human[0].findStat("EXP")->statVal += d->findStat("EXP")->statVal;

            cout << "\033[91m~ " << d->getName() << " has died!\033[0m\n";
            d = Enemy.erase(d);
            wait(700);
            for (auto hg : Human)
                cout << "~ " << hg.getName() << " has gained " << make("yel", Human[0].findStat("EXP")->statName) << ".\n";
            wait(250);
        }
        else
        {
            ++d;
        }
    }
}
/*
    UNIVERSAL,
    OUTSIDE_BATTLE,
    ON_BATTLE_START,
    ON_TURN_START,
    ON_ATTACK,
    ON_DEFEND,
    ON_HIT,
    ON_KILL,
    ON_ALLY_DEATH,
    ON_ENEMY_DEATH,
    RK1
*/
bool checkPCond(passives obj, int turn, int targetM, int targetS, vector<Monster> mList, vector<Player> hList)
{
    switch (obj.pCond)
    {
    case UNIVERSAL:
        return true;
        break;

    case ON_BATTLE_START:
        cout << hList[0].getName();
        cout << " 1800 ";
        return true;
        break;
    }
}

class Dungeon
{
  protected:
    string dName;
    int lvlDiff, floors;
    vector<item> dTreasure;
    vector<Monster> monList;
    Monster boss;
    int mBudget, bAdd, mAdd, totalMon = 0;

  public:
    Dungeon(string n, int l, vector<Monster> &mList, Monster &boss1, int f = -1) : dName(n), lvlDiff(l)
    {
        if (f == -1)
        {
            f = l;
        }
        floors = f;
        boss = boss1;

        if (lvlDiff < 6)
        {
            mAdd = 0;
            bAdd = 2;
            mBudget = 2;
        }
        else if (lvlDiff < 11)
        {
            mAdd = 1;
            bAdd = 1;
            mBudget = 4;
        }
        else if (lvlDiff < 16)
        {
            mAdd = 2;
            bAdd = 1;
            mBudget = 3;
        }
        else
        {
            mAdd = 2;
            bAdd = 2;
            mBudget = 5;
        }

        int count = 1;
        for (auto &m : mList)
        {
            m.findStat("Cost")->statVal = count;
            monList.push_back(m);
            count++;
        }

        boss.findStat("Cost")->statVal = count * 2;
    }

    void showDiff()
    {
        int arr[5] = {0};
        for (int i = 0; i < lvlDiff; i++)
        {
            arr[i % 5]++;
        }
        for (int i = 0; i < 5; i++)
        {
            switch (arr[i])
            {
            case 1:
                cout << "☆";
                break;
            case 2:
                cout << "★";
                break;
            case 3:
                cout << "✮";
                break;
            default:
                cout << "-";
            }
        }
        cout << endl;
    }

    void addMons(int flr1)
    {
        int cBudget = 0;
        bool isDone = false;
        do
        {
            int pick = dist(gen) % monList.size();
            float guyCost = monList[pick].findStat("Cost")->statVal * min({0.4, (0.05 * (lvlDiff % 5))});

            if ((guyCost + cBudget) <= mBudget)
            {
                Enemy.push_back(monList[pick]);
                if ((dist(gen) / 100.0 > (0.01 + (0.005 * lvlDiff))) && !isDone)
                {
                    cBudget += guyCost;
                }
                else
                {
                    isDone = true;
                }
                totalMon++;
            }

            else if (Enemy.size() > 1)
            {
                break;
            }

        } while (Enemy.size() < ((flr1 * (lvlDiff == 0 ? 1 : 2)) + mAdd));
    }

    void Ourturn()
    {
        Human[0].countdown();
        Human[0].checkLevel();
        wait(500);
        cout << flush;
        Human[0].display();
        wait(300);
    }

    void fight(int &targetS, int &targetM, bool &trig)
    {
        wait(300);
        cout << "\033[2K\033[A\033[2K\r";

        Human[0].showSkill();
        cout << "    «X» Cancel\n";
        string starget, mtarget;

        do
        {
            cout << "> ";

            cin >> starget;

            if (starget == "X" || starget == "x")
            {
                trig = true;
                // cout << flush;
                // wait(200);
                cout << make("gry", "~ Action canceled.") << flush;
                wait(300);
                for (int g = 0; g < Human[0].getSSize() + 4; g++)
                    cout << "\033[2K\033[A\033[2K\r";
                return;
            }

            try
            {
                targetS = stoi(starget);
            }
            catch (const invalid_argument e)
            {
                failure();
                continue;
            }

            if (targetS < 1 || targetS > Human[0].getSSize() || Human[0].isOnCD(targetS - 1))
            {
                cout << "\033[90m{ Invalid choice. Try again. }\033[0m" << flush;
                wait(300);
                cout << "\033[2K\033[A\033[2K\r";
                continue;
            }

            else
            {
                break;
            }

        } while (1);

        terminal();

        wait(150);
        for (int g = 0; g < Human[0].getSSize() + 3; g++)
            cout << "\033[2K\033[A\033[2K\r";

        wait(300);
        cout << " [ " << Human[0].findSkill(targetS - 1)->skDispName << " >>" << flush;
        wait(150);

        showMon();
        cout << "    «X» Cancel\n";
        do
        {
            cout << "> ";
            cin >> mtarget;

            if (mtarget == "X" || mtarget == "x")
            {
                trig = true;
                // cout << flush;
                // wait(200);
                cout << make("gry", "~ Action canceled.") << flush;
                wait(300);
                for (int g = 0; g < Human[0].getSSize() + 3; g++)
                    cout << "\033[2K\033[A\033[2K\r";
                return;
            }

            try
            {
                targetM = stoi(mtarget);
            }
            catch (const invalid_argument e)
            {
                failure();
                continue;
            }

            if (targetM < 1 || targetM > Enemy.size())
            {
                cout << "\033[90m{ Invalid choice. Try again. }\033[0m" << flush;
                wait(300);
                cout << "\033[2K\033[A\033[2K\r";
                cin.clear();
                continue;
            }

            else
            {
                break;
            }
        } while (1);

        for (int i = 0; i < Enemy.size() + 3; i++)
            cout << "\033[2K\033[A\033[2K\r";
        cout << "\033[A\033[" + to_string(7 + Human[0].findSkill(targetS - 1)->skDispName.length()) + "C"
             << Enemy[targetM - 1].getName() << " ]";

        int weight = Human[0].findSkill(targetS - 1)->atkWgt;
        behavior patt = Human[0].findSkill(targetS - 1)->wgtPattern;

        // int count = 0;
        // cout << Enemy.size();
        bool x = true;
        for (int i = -1; (i < weight - 1) && x; i++)
        {
            int c = 0;
            switch (patt)
            {
            case SINGLE:
            case VER:
                c = -1;
                break;
            case HOR:
                if ((i + 2) == Enemy.size())
                {
                    x = false;
                    break;
                }
            case PULSE:
                c = i;
                break;
            }
            Enemy[(targetM + c) % Enemy.size()].takeDmg(Human[0].calcDmg(targetS - 1, i + 2));
        }

        // apply cooldown
        Human[0].setCD(targetS - 1);

        trig = false;
    }

    /*void showGlobaInv()
    {
        cout << "┏  «I»tem  «W»eapon  «A»rmor  «S»crolls  ┓\n";
        cout << "|" << string(40, '=') << "|\n";
        bool trig = true;
        char choice = 'I';
        pair<string, string> edge = {"| ", "| "};
        while (trig)
        {
            switch (choice)
            {
            case 'I':
                sort(Office.begin(), Office.end(),
                     [](cubicle a, cubicle b)
                     {
                         return dynamic_pointer_cast<itemWpn>(a)
                     });
                break;
            }

            for (auto it : globaInv)
            {
                if (it == globaInv.end())
            {
                edge = {"┗ ", "┛"};
            }

                cout << edge.first << it->getiName(); //<< string((17 - *it->getinLength()), ' ') << ":13   ";
                // cout << irs << string((17 - irs.length()), ' ')  << ":22 " << edge.second << "\n";
                wait(200);
            }
        }
    }*/

    void processEveryone()
    {
        for (auto &h : Human)
        {
            h.processStatus();
        }

        for (auto &m : Enemy)
        {
            m.processStatus();
        }
    }

    void doOption(char opt, int &targetS, int &targetM, bool &shouldCont1, bool &shouldCont2)
    {
        if (opt == 'F' || opt == 'f')
        {
            fight(targetS, targetM /*% Enemy.size()*/, shouldCont2);

            // decide whos hit
            shouldCont1 = false;
        }

        if (opt == 'I' || opt == 'i')
        {
            // showGlobaInv();
            shouldCont1 = false;
        }
        terminal();
    }

    void playerActions(/*shared_ptr<Space> unit,*/ int &targetS, int &targetM)
    {
        Ourturn();

        char opt = ' ';
        bool shouldCont1 = true, shouldCont2 = true;

        do
        {
            cout << "> ";
            cin >> opt;
            if (cin.fail())
            {
                failure();
                continue;
            }

            switch (opt)
            {
            case 'f':
            case 'F':
            /*case 'i':
            case 'I':
            case 's':
            case 'S':*/
                // shouldContinue = false;
                terminal();
                break;

            default:
                // cout << "\033[2K\033[A\033[2K\r";
                failure();
                continue;
            }

            do
            {
                // shouldContinue = true;
                doOption(opt, targetS, targetM, shouldCont1, shouldCont2);

            } while (shouldCont1);
            shouldCont1 = true;
        } while (shouldCont2);
    }

    void enter()
    {
        wait(500);
        cout << "\n{ You have entered the [ " << dName << " Dungeon ] }\n ╰ Difficulty: ";
        showDiff();

        for (int flr = 0; flr < floors; flr++)
        {
            wait(1000);
            cout << "\n╼═───── Floor " << flr + 1 << " ─────═╾\n\n";
            wait(500);
            Human[0].checkLevel();
            Human[0].levelUp();

            if (flr == floors - 1)
            {
                Enemy.push_back(boss);
                cout << "{ You feel a chill... " << flush;
                wait(1000);
                cout << "⟨ " << Enemy[0].getName() << " ⟩ " << flush;
                wait(500);
                cout << "appears before you }\n";
                wait(200);
            }
            else
            {
                addMons(flr);
                cout << "{ You encounter... ";

                for (auto m : Enemy)
                {
                    cout << "⟨ " << m.getName() << " ⟩ ";
                }

                cout << "}\n";
            }

            // here assign cubicles

            // 3 types, before player, player and after player

            for (int tu = 0; !Enemy.empty(); tu++)
            {
                int targetS = 1, targetM = 1; //, cu = 0;
                // bool rBlock = true;

                for (auto &hg : Enemy)
                {
                    int maxdex = hg.findStat("Dexterity")->statVal + hg.findStat("Dexterity")->statModif;
                    if (maxdex < 50)
                        maxdex = 1;
                    else if (maxdex < 80)
                        maxdex = 2;
                    else
                        maxdex = 3;

                    for (int i = 0; i < maxdex; i++)
                        Office.push_back(cubicle(make_shared<Monster>(hg)));
                }

                for (auto &hg : Human)
                {
                    int maxdex = hg.findStat("Dexterity")->statVal + hg.findStat("Dexterity")->statModif;
                    if (maxdex < 50)
                        maxdex = 1;
                    else if (maxdex < 80)
                        maxdex = 2;
                    else
                        maxdex = 3;

                    for (int i = 0; i < maxdex; i++)
                        Office.push_back(cubicle(make_shared<Player>(hg)));
                }

                // here sort cubicles
                sort(Office.begin(), Office.end(),
                     [](cubicle a, cubicle b)
                     {
                         return a.getWorker()->findStat("Dexterity")->statVal >= b.getWorker()->findStat("Dexterity")->statVal;
                     });

                wait(800);
                cout << "\n\033[90m || Turn " << tu + 1 << " ||\033[0m" << flush;
                wait(200);

                for (auto &sf : Office)
                {
                    if (dynamic_pointer_cast<Monster>(sf.getWorker()))
                    {
                        int dice = (dist(gen) % Human.size());
                        int die = (dist(gen) % sf.getWorker()->getSSize());
                        Human[dice].takeDmg(sf.getWorker()->calcDmg(die));

                        for (auto &m : sf.getWorker()->rollSfx(die))
                        {
                            Human[dice].addStatus(m);
                        }
                        KTD();
                        continue;
                    }
                    else if (dynamic_pointer_cast<Player>(sf.getWorker()))
                    {
                        playerActions(targetS, targetM);
                        processEveryone();

                        cout << '\n';
                        wait(500);
                        // attack enemy

                        // apply status
                        for (auto &h : sf.getWorker()->rollSfx(targetS - 1))
                        {
                            Enemy[targetM - 1].addStatus(h);
                        }

                        KTD();

                        break;
                    }
                } // for

                // enemy attack
                /*for (auto &h : Enemy)
                {
                    int dice = (dist(gen) % Human.size());
                    int die = (dist(gen) % h.getSSize());
                    Human[dice].takeDmg(h.calcDmg(die));

                    for (auto &m : h.rollSfx(die))
                    {
                        Human[dice].addStatus(m);
                    }
                }*/
                Office.clear();
                // end of turn
            }
            mBudget += bAdd;
            // end of floor
        }
        // end of start()

        cout << "\n╼═───── ─────═╾\n\n"
             << "{ You have conquered the ⟨ "
             << dName << " ⟩ dungeon }";

        wait(500);
        cout << "\n[ Claim your prize ]";

        int loot = (10 + (totalMon * (2 * lvlDiff)) + (floors * lvlDiff));
        dTreasure = {itemCurr("Gold", "Currency", loot)};
    }
    // end of dngn
};

int main()
{
    srand(time(0));
    vector<stats> wrst = {
        stats("Strength", 4),
        stats("Magic", 1),
        stats("Energy", 3),
        stats("Defense", 3),
        stats("Dexterity", 2),
        stats("Luck", 1),
        stats("Health", 15),
        stats("lvl", 1, false, 0),
        stats("EXP", 0, false, 0),
        stats("chp", 15, false, 0),
        stats("cen", 3, false, 0)};
    vector<stats> mgst = {
        stats("Strength", 1),
        stats("Magic", 4),
        stats("Energy", 3),
        stats("Defense", 1),
        stats("Dexterity", 3),
        stats("Luck", 2),
        stats("Health", 10),
        stats("lvl", 1, false, 0),
        stats("EXP", 0, false, 0),
        stats("chp", 10, false, 0),
        stats("cen", 3, false, 0)};

    vector<stats> m1st = {
        stats("Strength", 1),
        stats("Magic", 1),
        stats("Defense", 0),
        stats("Dexterity", 0),
        stats("Luck", 0),
        stats("Health", 4),
        stats("lvl", 1, false, 0),
        stats("EXP", 10 /*3*/, false, 0),
        stats("chp", 4 /*4*/, false, 0),
    };
    vector<stats> m2st = {
        stats("Strength", 4),
        stats("Magic", 0),
        stats("Defense", 0),
        stats("Dexterity", 1),
        stats("Luck", 0),
        stats("Health", 5),
        stats("lvl", 1, false, 0),
        stats("EXP", 10 /*3*/, false, 0),
        stats("chp", 5, false, 0),
    };
    vector<stats> m3st = {
        stats("Strength", 5),
        stats("Magic", 0),
        stats("Defense", 2),
        stats("Dexterity", 1),
        stats("Luck", 0),
        stats("Health", 10),
        stats("lvl", 5, false, 0),
        stats("EXP", 6, false, 0),
        stats("chp", 10, false, 0),
    };
    vector<stats> m4st = {
        stats("Strength", 2),
        stats("Magic", 0),
        stats("Defense", 1),
        stats("Dexterity", 1),
        stats("Luck", 0),
        stats("Health", 3),
        stats("lvl", 1, false, 0),
        stats("EXP", 0, false, 0),
        stats("chp", 3, false, 0),
    };
    vector<stats> m5st = {
        stats("Strength", 1),
        stats("Magic", 0),
        stats("Defense", 0),
        stats("Dexterity", 3),
        stats("Luck", 0),
        stats("Health", 2),
        stats("lvl", 1, false, 0),
        stats("EXP", 0, false, 0),
        stats("chp", 2, false, 0),
    };

    // auto sword = make_shared<itemWpn>("Iron sword", "1-hand sword", "Normal", "Rough", map<string, int>{{"Damage", 1}});

    auto sword = make_shared<itemWpn>("Iron sword", "Sword", "Normal", "Rough", pair<string, vector<string>>{"han", {}}, map<string, int>{{"PDamage", 1}});

    auto staff = make_shared<itemWpn>("Wooden wand", "Wand", "Normal", "Rough", pair<string, vector<string>>{"han", {}}, map<string, int>{{"MDamage", 1}});

    // auto ironchest = make_shared<itemAcc>("Armor (I)", "Chest", "Normal", "Rough", map<string, int>{{"Defense", 1}, {"Dexterity", -1}});

    auto sleevesI = make_shared<itemAcc>("Sleeve (I)", "Arm", "Normal", "Rough", pair<string, vector<string>>{"sh", {"han", "fa", "el", "wr", "har"}}, map<string, int>{{"Defense", 4}});

    //    auto bluerobes = make_shared<itemAcc>("Robes (B)", "Chest", "Normal", "Rough", map<string, int>{{"Damage", 1}, {"Magic", 1}});

    string buff = " ";
    int prof, cont = 0;

    cout << " |\\ || | | |—ī /\033[97;4m—\033[0m →┓ | |\n";
    cout << " |/ L√ |\\| |_y \\_  L√ |\\|\n";
    cout << "{ Press any key to start the game }" << endl;
    cin >> buff;
    cin.clear();
    wait(500);
    clearScreen();

    cout << "[  What is your class «1» Rust Knight «2» Lost Believer ]\n";
    do
    {
        cout << "> ";
        cin >> prof;
        // cout << "\n";

        if (cin.fail())
        {
            failure();
            continue;
        }

        Player RK("Rust Knight", wrst);
        Player LB("Lost Believer", mgst);

        switch (prof)
        {
        case 1:
            // Human.push_back(Player("Rust Knight", wrst));
            Human.push_back(RK.joinParty());
            Human[0].addItem(sword);
            Human[0].equipItem(sword);
            Human[0].addItem(sleevesI);
            Human[0].equipItem(sleevesI);
            break;

        case 2:
            Human.push_back(LB.joinParty());
            Human[0].addItem(staff);
            Human[0].equipItem(staff);
            Human[0].addItem(sleevesI);
            Human[0].equipItem(sleevesI);
            // Human[0].addItem(bluerobes);
            break;

        default:
            cout << "\033[90m{ Error, invalid answer }\033[0m" << flush;
            wait(300);
            cout << "\033[2K\033[A\033[2K\r";
            continue;
        }
        // Human[0].showLimbs();
        wait(200);
        Human[0].showSkill();
        Human[0].showStat();
        Human[0].showInv();
        // cout << "\n" << Human[0].findStat("Aggravation")->statVal;

        wait(300);
        cout << "\n[ Confirm? « Y » « N »]\n> ";
        cin >> buff;
        if ((buff == "Y") || (buff == "y"))
        {
            cont = 1;
        }
        else
        {
            Human.clear();
            skillPool.clear();
            globaInv.clear();
            clearScreen();

            cout << "[  What is your class «1» Rust Knight «2» Mage ]\n";
        }

    } while (cont != 1);

    vector<Monster> field = {
        Monster("Straw Dummy", m1st,
                {
                    make_shared<skills>("Stand", 0, 1),
                    make_shared<skills>("Glare", 0, 1),
                }),
        Monster("White Rabbit", m2st,
                {
                    make_shared<skills>("Tackle", 1, 1),
                    make_shared<skills>("Nibble", 1, 1),
                }

                )};
    Monster boss("Black Rabbit", m3st,
                 {
                     make_shared<skills>("Quick Charge", 2, 1),
                     make_shared<skills>("Kick", 1, 1),
                 });

    wait(400);
    clearScreen();

    Dungeon starter("Starter", 3, field, boss, 3);
    Dungeon straw("Straw", 1, field, boss, 1);
    starter.enter();
    straw.enter();

    return 0;
}