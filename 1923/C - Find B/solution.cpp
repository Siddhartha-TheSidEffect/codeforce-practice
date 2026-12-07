#include <bits/stdc++.h>
using namespace std;
 
using ll=long long;
using vll=vector<long long>;
 
 
#define Mat2D_ROW(mat, n, m) vector<vector<long long>> mat(n, vector<long long>(m)); \
                      for(int i = 0; i < n; ++i) for(int j = 0; j < m; ++j) cin >> mat[i][j];
 
#define Mat2D_COL(mat, n, m) vector<vector<long long>> mat(m, vector<long long>(n)); \
                      for(int i = 0; i < n; ++i) for(int j = 0; j < m; ++j) cin >> mat[j][i];                     
 
 
 
const ll MOD=1e9+7; 
const ll INF=1e18;
 
ll gcd(ll a,ll b){return b==0?a:gcd(b,a%b);}
ll lcm(ll a,ll b){return(a/gcd(a,b))*b;}
ll binpow(ll a,ll b,ll m=MOD){a%=m;ll res=1;while(b>0){if(b&1)res=res*a%m;a=a*a%m;b>>=1;}return res;}
bool isPrime(int n){if(n<=1)return false;if(n<=3)return true;if(n%2==0||n%3==0)return false;for(int i=5;i*i<=n;i+=6){if(n%i==0||n%(i+2)==0)return false;}return true;}
ll modInverse(ll n,ll m=MOD){return binpow(n,m-2,m);}
ll add(ll a,ll b,ll m=MOD){ll ans=(((a%m)+(b%m))%m);if(ans<0)ans+=m;return ans;}
ll sub(ll a,ll b,ll m=MOD){ll ans=(((a%m)-(b%m))%m);if(ans<0)ans+=m;return ans;}
ll mul(ll a,ll b,ll m=MOD){ll ans=(((a%m)*(b%m))%m);if(ans<0)ans+=m;return ans;}
 
 
//for interactive problems(use C++ 20 to use contains fucntion of map )
//map<int,int> prev_values;
//int query(int index) {
    //if (prev_values.contains(index)) {
        //return prev_values[index];
    //}
    //if(index==0||index==1) return INF;
    //cout << "? " << index << endl;
    //int res;
    //cin>>res;
    //return prev_values[index] = res;
    
//}
// ================= BINARY SEARCH (Two-Zone Invariant) =================
//
// 1. THE 2-ZONE MODEL (1 Wall)
//    [ Left Zone: cond(x) == TRUE ] | [ Right Zone: cond(x) == FALSE ]
//                                  l r   <-- stops when (r - l == 1)
//
//    3 Guarantees:
//      1) l ALWAYS stays in Left Zone  (start: l = min_ans - 1, fake safe)
//      2) r ALWAYS stays in Right Zone (start: r = max_ans + 1, fake safe)
//      3) Test mid: (cond(mid)) ? l = mid : r = mid;
//
//    When (r - l == 1), l and r sit right on opposite sides of the wall:
//      l = LAST  element where cond(x) is TRUE   (min_ans - 1 if none)
//      r = FIRST element where cond(x) is FALSE  (max_ans + 1 if none)
//
// 2. HOW TO BUILD cond(mid) FOR ANY PROBLEM
//    Rule: cond(mid) MUST be TRUE on the left and FALSE on the right.
//    Ask: "Do I want the FIRST valid (min) or the LAST valid (max)?"
//
//    - Want FIRST valid x (minimize answer -> pick r):
//        Put INVALID (too small) in Left Zone, VALID in Right Zone.
//        cond(mid) = "is mid still INVALID?"   -> ans = r
//        Example (first >= target): cond is (f(mid) < target)  -> ans = r
//
//    - Want LAST valid x (maximize answer -> pick l):
//        Put VALID (ok) in Left Zone, INVALID (too big) in Right Zone.
//        cond(mid) = "is mid still VALID?"     -> ans = l
//        Example (last <= target):  cond is (f(mid) <= target) -> ans = l
//
//    (If f(x) is decreasing instead of increasing, just flip < / <=.)
//
// 3. THE 3-ZONE MODEL (2 Walls: Too Small | VALID | Too Big)
//    [  f(x) < L  ] | [  L <= f(x) <= R  ] | [  f(x) > R  ]
//                   ^                      ^
//                Wall 1                 Wall 2
//               (first_x)              (last_x)
//
//    Split into TWO separate binary searches (RESET l and r before #2!):
//      Search 1 (Wall 1 -> first valid):
//        Left = (f(mid) < L)   | Right = (f(mid) >= L)  -> first_x = r
//      Search 2 (Wall 2 -> last valid):
//        Left = (f(mid) <= R)  | Right = (f(mid) > R)   -> last_x  = l
//
//    Count of valid x = max(0LL, last_x - first_x + 1)
//    (Works even if 0 elements are valid: first_x > last_x gives 0.)
//
// 4. COPY-PASTE SKELETON
//    ll l = min_ans - 1, r = max_ans + 1;
//    while (r - l > 1) {
//        ll mid = l + (r - l) / 2;   // avoids overflow for large bounds
//        (cond(mid)) ? l = mid : r = mid;
//    }
//    // Reset l = min_ans - 1, r = max_ans + 1 if running a 2nd search!
// ======================================================================
    
#ifndef ONLINE_JUDGE
#define debug(x) cerr<<#x<<" "; _print(x); cerr<<endl;
#else
#define debug(x)
#endif
void _print(ll t) {cerr<<t;}
void _print(int t) {cerr<<t;}
void _print(string t) {cerr<<t;}
void _print(char t) {cerr<<t;}
void _print(double t) {cerr<<t;}
template <class T, class V> void _print(pair <T, V> p);
template <class T> void _print(vector<T>v);
template <class T, class V> void _print(pair <T, V> p) {cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}";}
template <class T> void _print(vector <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " "; } cerr << "]";}
 
bool query(ll l,ll r,const vll& presum,const vll& preone){
    ll len=r-l+1;
    if(len==1)return false;
    ll sum=presum[r]-presum[l-1];
    ll one=preone[r]-preone[l-1];
    return sum>=len+one;
 
}
void solve() {
    ll n,k;cin>>n>>k;
    vll arr(n+1,0),presum(n+1,0),preone(n+1,0);
    for(ll i=1;i<=n;i++){cin>>arr[i];}
    presum[1]=arr[1];
    for(ll i=2;i<=n;i++){presum[i]=arr[i]+presum[i-1];}
    if(arr[1]==1)preone[1]=1;
    for(ll i=2;i<=n;i++){preone[i]=(arr[i]==1)+preone[i-1];}
    while(k--){
        ll l,r;
        cin>>l>>r;
        bool ans=query(l,r,presum,preone);
        if(ans){cout<<"YES"<<endl;}
        else{cout<<"NO"<<endl;}
    }
  
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int T=1;
    if(cin>>T){
        while(T--){
            solve();
        }
    }else{
        solve();
    }
    return 0;
}