// My solution
// https://lightoj.com/problem/investigation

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

ll dp[11][2][85][85];

ll dfs(ll pos, ll l, ll k, const string &dig, bool tight, ll summod, ll sumdigmod) {
    if (pos == l) {
        return (summod == 0 && sumdigmod == 0) ? 1 : 0;
    }
    if (dp[pos][tight][summod][sumdigmod] != -1) {
        return dp[pos][tight][summod][sumdigmod];
    }

    ll ans = 0;
    ll maxdig = (tight ? dig[pos] - '0' : 9);
    for (ll i = 0; i <= maxdig; i++) {
        bool nexttight = (tight && i == maxdig);
        ans += dfs(pos + 1, l, k, dig, nexttight, (summod * 10 + i) % k, (sumdigmod + i) % k);
    }
    return dp[pos][tight][summod][sumdigmod] = ans;
}

void solve(int tc) {
    ll a, b, k;
    cin >> a >> b >> k;

    if (k > 82) {
        cout << "Case " << tc << ": 0\n";
        return;
    }

    string as = to_string(a - 1);
    string bs = to_string(b);

    memset(dp, -1, sizeof(dp));
    ll ansB = dfs(0, bs.size(), k, bs, 1, 0, 0);

    memset(dp, -1, sizeof(dp));
    ll ansA = dfs(0, as.size(), k, as, 1, 0, 0);

    cout << "Case " << tc << ": " << ansB - ansA << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    //permute(200005);  // Remember to remove it from comment when you have to find factorial or modInverse of factorial

    //sieve_of_eratosthenes();  // Always check n is upto which value

    int t; cin>>t;
    for (int tc = 1; tc <= t; tc++) {
        solve(tc);
    }
    return 0;
}
