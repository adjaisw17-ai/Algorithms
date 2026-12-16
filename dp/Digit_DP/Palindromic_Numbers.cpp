// https://lightoj.com/problem/palindromic-numbers

#include <bits/stdc++.h>
using namespace std;
using ll=long long;

#define f(i, a, b) for (ll i = a; i < b; ++i)

// see if this is greedy question
// see if this question has some kind of monotonic relation by changing the index add next index element or by decreasing
// think of binary search
// check if adding or subtracting index in array elements give a new fundamental property or give a new perspective or not
// derive mathematical relation
// think of particular algorithim
// remember taking example and indexing always work
// think in reverse 
// if nothing worksout think dp

// 1. Declaration (Min-Heap of pairs)
// priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<pair<ll,ll>>> pq;

// 2. Declaration (Normal Min-Heap)
// priority_queue<ll, vector<ll>, greater<ll>> minHeap;

// 3. Declaration (Normal Max-Heap)
// priority_queue<int> maxHeap;

// Remember the precedence order of operators... write (x&1)==0 instead of x&1==0, write (x|(1ll<<i))-x instead of x|(1ll<<i)-x
// When you have to erase in a vector, use multiset... it is a better data structure. It automatially sorts and erasing takes (long n) time

const ll MOD=998244353;
vector<ll> fact, invFact;
vector<bool> sieve(1e6+7,true);

ll power(ll base, ll exp) {
  ll res = 1;
  base %= MOD;
  while (exp > 0) {
    if (exp % 2 == 1) res = (res * base) % MOD;
    base = (base * base) % MOD;
    exp /= 2;
  }
  return res;
}

ll modInverse(ll n) {
   return power(n, MOD - 2);
}

ll nCr(ll n, ll r) {
   if (r < 0 || r > n) return 0;
     return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

void permute(ll n) {
   fact.resize(n + 2, 1);
   invFact.resize(n + 2, 1);
   f(i, 1, n + 1) {
     fact[i] = (fact[i - 1] * i) % MOD;
   }
   invFact[n] = modInverse(fact[n]);
   for (ll i = n - 1; i >= 1; --i) {
     invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
   }
}

void sieve_of_eratosthenes(){
   sieve[0]=false;
   sieve[1]=false;
   for (ll p = 2; p * p < 1e6+7; p++) {
     if (sieve[p]) {
       for (ll i = p * p; i < 1e6+7; i += p) {
           sieve[i] = false;
       }
     }
   }
}

ll dp[18][2][19];

ll dfs(int pos,bool tight,int firstidx,string& s){
    ll L=s.length();
    if(firstidx!=-1 && pos==firstidx+(L-firstidx+1)/2) {
        if(!tight) return 1;
        string pal=s;
        for(ll i=0;i<L/2;i++) {
            pal[L-1-i]=pal[i];
        }
        return (pal<=s)? 1:0;
    }
    if(pos==s.length()){
        return 1;
    }
    if(dp[pos][tight][firstidx+1]!=-1) return dp[pos][tight][firstidx+1];
    ll maxdig=(tight? s[pos]-'0':9);
    ll ans=0;
    for(ll i=0;i<=maxdig;i++){
        bool nexttight=(tight && i==maxdig);
        if(firstidx==-1){
            if(i==0){
                ans+=dfs(pos+1,nexttight,firstidx,s);
            }
            else{
                ans+=dfs(pos+1,nexttight,pos,s);
            }
        }
        else{
            ans+=dfs(pos+1,nexttight,firstidx,s);
        }
    }
    return dp[pos][tight][firstidx+1]=ans;
}

void solve(ll tc){
    ll x,y;
    cin>>x>>y;
    if(x>y) swap(x,y);
    string sx=to_string(x-1);
    string sy=to_string(y);
    ll ansy=0;
    ll ansx=0;
    
    if(y!=0){
        memset(dp,-1,sizeof(dp));
        ansy=dfs(0,1,-1,sy);
    } 
    if(x!=0){
        memset(dp,-1,sizeof(dp));
        ansx=dfs(0,1,-1,sx);
    }
    // cout<<ansy<<" "<<ansx<<endl;
    cout<<"Case "<<tc<<": "<<ansy-ansx<<endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    //permute(200005);  // Remember to remove it from comment when you have to find factorial or modInverse of factorial

    //sieve_of_eratosthenes();  // Always check n is upto which value

    int t; cin>>t;
    for(ll i=1;i<=t;i++){
        solve(i);
    }
    return 0;
}
