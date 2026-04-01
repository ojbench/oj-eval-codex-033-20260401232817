#include <cassert>
#include <list>
#include <vector>
#include <ctime>
#include <cstdio>
#include <cstdlib>

#include "src.hpp"

using std::printf;
const int MAXN = 2000;

template<typename T>
bool equal(const std::list<T> &x, const sjtu::list<T> &y) {
    if (x.size() != y.size()) return false;
    auto itx = x.cbegin();
    auto ity = y.cbegin();
    for (; itx != x.cend() && ity != y.cend(); ++itx, ++ity)
        if (!(*itx == *ity)) return false;
    return true;
}

struct Int {
    static int born, dead;
    int val;
    Int(int v): val(v) { ++born; }
    Int(const Int &o): val(o.val) { ++born; }
    Int &operator=(const Int &o){ ++born; ++dead; val = o.val; return *this; }
    bool operator==(const Int &o) const { return val==o.val; }
    bool operator!=(const Int &o) const { return val!=o.val; }
    friend bool operator<(const Int &a, const Int &b){ return a.val > b.val; }
    ~Int(){ ++dead; }
};
int Int::born=0; int Int::dead=0;

int rands(){ return int(rand()<<15) + int(rand()); }
std::vector<int> generator(int n=MAXN){ std::vector<int> v; v.reserve(n); for(int i=0;i<n;++i) v.push_back(rands()); return v; }

int main(){
    srand((unsigned)time(NULL));
    // Push/pop
    {
        auto ret = generator(MAXN);
        std::list<Int> stdlist; sjtu::list<Int> mylist;
        for(int x: ret){ Int t(x); if(rands()%2) stdlist.push_back(t), mylist.push_back(t); else stdlist.push_front(t), mylist.push_front(t);}    
        for(int i=0;i<MAXN/2;i++){ if(rands()%2) stdlist.pop_back(), mylist.pop_back(); else stdlist.pop_front(), mylist.pop_front(); }
        assert(equal(stdlist,mylist));
    }
    // Iterator random walk
    {
        auto ret = generator(MAXN);
        std::list<Int> stdlist; sjtu::list<Int> mylist;
        for(int x: ret){ Int t(x); stdlist.push_back(t); mylist.push_back(t);} 
        for(int i=0;i<MAXN/2;i++){ int gap = rands()%stdlist.size(); auto it1=stdlist.begin(); auto it2=mylist.begin(); for(int j=0;j<gap;++j){ ++it1; ++it2; } assert(*it1==*it2); }
        for(int i=0;i<MAXN/2;i++){ int gap = rands()%stdlist.size()+1; auto it1=stdlist.end(); auto it2=mylist.end(); for(int j=0;j<gap;++j){ --it1; --it2; } assert(*it1==*it2); }
    }
    // Insert/erase
    {
        auto ret = generator(MAXN/2);
        std::list<Int> stdlist; sjtu::list<Int> mylist;
        auto it1 = stdlist.end(); auto it2 = mylist.end();
        for(int x: ret){ Int t(x); it1 = stdlist.insert(it1, t); it2 = mylist.insert(it2, t); stdlist.insert(it1, t); mylist.insert(it2, t); int gap = rands()%stdlist.size(); it1 = stdlist.begin(); it2=mylist.begin(); for(int i=0;i<gap;++i){ ++it1; ++it2; } }
        assert(equal(stdlist,mylist));
        for(int i=0;i<MAXN/2;i++){ int gap = rands()%stdlist.size(); it1 = stdlist.begin(); it2 = mylist.begin(); for(int j=0;j<gap;++j){ ++it1; ++it2; } stdlist.erase(it1); mylist.erase(it2); }
        assert(equal(stdlist,mylist));
    }
    // size/clear
    {
        auto ret = generator(MAXN);
        std::list<Int> stdlist; sjtu::list<Int> mylist; 
        for(int x: ret){ Int t(x); stdlist.push_front(t); mylist.push_front(t); assert(stdlist.size()==mylist.size()); }
        stdlist.clear(); mylist.clear(); assert(mylist.empty() && mylist.size()==0);
    }
    printf("ok\n");
    return 0;
}

