#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <ctime>
#include <cstring>
#include <io.h>
#include <direct.h>


#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(x) _mkdir(x)
#else
    #include <sys/stat.h>
    #define MKDIR(x) mkdir(x, 0755)
#endif

using namespace std;

/* ================= SHA1 ================= */

typedef unsigned int uint32;

struct SHA1 {
    uint32 h0=0x67452301,h1=0xEFCDAB89,h2=0x98BADCFE,h3=0x10325476,h4=0xC3D2E1F0;
    string data;

    static uint32 rol(uint32 x, uint32 n) {
        return (x<<n)|(x>>(32-n));
    }

    void update(const string& s) { data+=s; }

    string final() {
        uint64_t bitlen=data.size()*8;
        data+=char(0x80);
        while((data.size()*8)%512!=448) data+=char(0);
        for(int i=7;i>=0;i--) data+=char((bitlen>>(i*8))&0xff);

        for(size_t i=0;i<data.size();i+=64){
            uint32 w[80]={};
            for(int j=0;j<16;j++)
                w[j]=(unsigned char)data[i+4*j]<<24|
                     (unsigned char)data[i+4*j+1]<<16|
                     (unsigned char)data[i+4*j+2]<<8|
                     (unsigned char)data[i+4*j+3];
            for(int j=16;j<80;j++)
                w[j]=rol(w[j-3]^w[j-8]^w[j-14]^w[j-16],1);

            uint32 a=h0,b=h1,c=h2,d=h3,e=h4,f,k,t;
            for(int j=0;j<80;j++){
                if(j<20){f=(b&c)|(~b&d);k=0x5A827999;}
                else if(j<40){f=b^c^d;k=0x6ED9EBA1;}
                else if(j<60){f=(b&c)|(b&d)|(c&d);k=0x8F1BBCDC;}
                else{f=b^c^d;k=0xCA62C1D6;}
                t=rol(a,5)+f+e+k+w[j];
                e=d; d=c; c=rol(b,30); b=a; a=t;
            }
            h0+=a; h1+=b; h2+=c; h3+=d; h4+=e;
        }
        stringstream ss;
        ss<<hex<<h0<<h1<<h2<<h3<<h4;
        return ss.str();
    }
};

bool isLikelyCommitHash(const string& s) {
    if (s.length() != 40) return false;
    for (char c : s) {
        if (!isxdigit(c)) return false;
    }
    return true;
}

string sha1File(const string& file) {
    ifstream f(file, ios::binary);
    stringstream buf; buf<<f.rdbuf();
    SHA1 s; s.update(buf.str());
    return s.final();
}

/* ================= VCS CORE ================= */

string getHEAD() {
    ifstream f(".miniVCS/HEAD");
    string h;
    if (f.good())
        getline(f, h);
    return h;
}


void setHEAD(const string& h) {
    ofstream(".miniVCS/HEAD")<<h;
}

void initRepo() {
    MKDIR(".miniVCS");
    MKDIR(".miniVCS/objects");
    MKDIR(".miniVCS/commits");
    ofstream(".miniVCS/HEAD");
    cout<<"Initialized repository\n";
}

map<string,string> readCommit(
    const string& id,
    string& parent,
    string& msg,
    int& fileCount
) {
    map<string,string> snap;
    ifstream f(".miniVCS/commits/" + id);

    getline(f, parent);
    getline(f, msg);
    f >> fileCount;

    string file, hash;
    while (f >> file >> hash)
        snap[file] = hash;

    return snap;
}



void commitAll(const string& msg) {
    map<string, string> curr;

    struct _finddata_t fileinfo;
    intptr_t handle = _findfirst("*.*", &fileinfo);

    if (handle == -1) {
        cout << "No files to commit\n";
        return;
    }

    do {
        string file = fileinfo.name;

        // Ignore directories and VCS internals
        if (fileinfo.attrib & _A_SUBDIR) continue;
        if (file == "vcs.exe" || file == "vcs") continue;
        if (file == ".miniVCS") continue;

        // Hash file content
        string hash = sha1File(file);
        curr[file] = hash;

        // Store object if not already stored
        ifstream chk(".miniVCS/objects/" + hash, ios::binary);
        if (!chk) {
            ifstream src(file, ios::binary);
            ofstream dst(".miniVCS/objects/" + hash, ios::binary);
            dst << src.rdbuf();
            src.close();
            dst.close();
        }

    } while (_findnext(handle, &fileinfo) == 0);

    _findclose(handle);

    // Build commit hash from snapshot + parent
    string parent = getHEAD();
    string data = parent + msg;
    for (auto& p : curr)
        data += p.first + p.second;

    SHA1 s;
    s.update(data);
    string commitID = s.final();

    // Write commit object
  ofstream c(".miniVCS/commits/" + commitID);
c << parent << "\n";
c << msg << "\n";
c << curr.size() << "\n";
for (auto& p : curr)
    c << p.first << " " << p.second << "\n";
c.close();


    setHEAD(commitID);
    cout << "Committed " << commitID << "\n";
}

void logHistory() {
    string h = getHEAD();

    while (!h.empty()) {
        string parent, msg;
        int fileCount;

        readCommit(h, parent, msg, fileCount);

        cout << "commit " << h << "\n";
        cout << "    message: " << msg << "\n";
        cout << "    files: " << fileCount << "\n\n";

        h = parent;   // move to previous commit
    }
}

void logAllCommits() {
    struct _finddata_t fileinfo;
    intptr_t handle = _findfirst(".miniVCS/commits/*", &fileinfo);

    if (handle == -1) {
        cout << "No commits found\n";
        return;
    }

    do {
        string commitID = fileinfo.name;
        if (commitID == "." || commitID == "..") continue;

        string parent, msg;
        int fileCount;
        readCommit(commitID, parent, msg, fileCount);

        cout << "commit " << commitID << "\n";
        cout << "    message: " << msg << "\n";
        cout << "    files: " << fileCount << "\n\n";

    } while (_findnext(handle, &fileinfo) == 0);

    _findclose(handle);
}

void showHEAD() {
    string h = getHEAD();
    if (h.empty())
        cout << "HEAD is not set\n";
    else
        cout << "HEAD -> " << h << "\n";
}



void checkout(const string& id) {
   string parent, msg;
int fileCount;
auto snap = readCommit(id, parent, msg, fileCount);


    // Clean tracked files
    for (auto& p : snap) {
        remove(p.first.c_str());
    }

    // Restore snapshot
    for (auto& p : snap) {
        ifstream src(".miniVCS/objects/" + p.second, ios::binary);
        ofstream dst(p.first, ios::binary);
        dst << src.rdbuf();
        src.close();
        dst.close();
    }

    setHEAD(id);
    cout << "Checked out " << id << "\n";
}


/* ================= MAIN ================= */

int main(int argc,char*argv[]){
    if(argc<2) return 0;
    string c=argv[1];

    if(c=="init") initRepo();
    else if (c == "commit") {
    if (argc >= 4 && string(argv[2]) == "-m") {
        commitAll(argv[3]);
    } else {
        cout << "Usage: vcs commit -m \"message\"\n";
    }
}

    else if (c == "log") {
    if (argc == 3 && string(argv[2]) == "--all")
        logAllCommits();
    else
        logHistory();
}

else if (c == "head") showHEAD();


    else if(c=="checkout" && argc>=3) checkout(argv[2]);
    else cout<<"Unknown command\n";
}
