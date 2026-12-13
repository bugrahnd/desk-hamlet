// live.h'nin macOS hali: hangi pencere bekliyor, projeyi acma, git calistirma
static vector<int> w_ids(const vector<DWORD>&v){return vector<int>(v.begin(),v.end());}
static vector<DWORD> parents(DWORD pid){auto v=mac_parents((int)pid);return vector<DWORD>(v.begin(),v.end());}
static bool hostFront(const vector<DWORD>&v){DWORD p=(DWORD)mac_frontPid();return p&&std::find(v.begin(),v.end(),p)!=v.end();}
