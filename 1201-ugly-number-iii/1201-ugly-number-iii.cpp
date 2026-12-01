class Solution {
public:
    long long ab,bc,ac,abc;
    long long a,b,c;
    
    // since LCM calculation me integer overflow aara toh custom likh diya lcm ka logic 
    long long lcm(long long x, long long y) {
    return x / gcd(x, y) * y;
}

    long long check(long long val){
        // count karo kitne ugly bande hai in range [1,val] tak me
        long long ans=0;
        // divisible by a wale kitne bande
        ans+=(val/a);
        // divisible by b wale kitne bande
        ans+=(val/b);
        // divisible by c wale kitne bande
        ans+=(val/c);

        // ab kuch values counted twice like divisible by both (a,b),(b,c),(a,c), inko remove karo ans se
        
        // divisible by (a,b) wale remove once since these values have been counted twice upar
        ans-=(val/ab);
        // divisible by (c,b) wale remove once since these values have been counted twice upar
        ans-=(val/bc);
        // divisible by (a,c) wale remove once since these values have been counted twice upar
        ans-=(val/ac);

        // lekin ab ye value jo 1 bari remove karni thi ab 2 bari remove ho gayi, like if val was divisible by all a,b,c, then

        // first the val was counted +1 since val%a==0,val%b==0,val%c==0,
        // overall same value counted 3 times

        // then -1 since val%(lcm(a,b))==0,val%(lcm(a,c))==0,val%(lcm(c,b))==0
        // overall same value removed 3 times, since if value divisible by a and b both then lcm(a,b) me remove hogi, again lcm(b,c) me remove hogi since divisible by b, again lcm(a,c) me remove hogi since divisible by a,

        // toh this value counted=+3-3=0 times, but we need to count it once,

        // this value is divisible by all a,b,c meaning its multiple of lcm(a,b,c) toh vo add kar denge
        ans+=(val/abc);

        // val/abc-> itne values are in range [1,val] which are divisible by all a,b,c 

        // bhej do ans sab sahi hai ab
        return ans;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        this->a=a;
        this->b=b;
        this->c=c;

        // constraint se clear hai ki binary search lagega yaha

        // we will need lcm(a,b),lcm(b,c) and lcm(a,c) aage chal kar nikal kar rakh lo yehi
        ab=lcm(a,b);
        bc=lcm(c,b);
        ac=lcm(a,c);
        abc=lcm(a,bc);

        // constraints se we know ans is in range [1,2*10^9] wahi range lelo kya hi hai ab
        long long l=1,r=2e9;
        long long ans=r;

        // chala lo loop
        while(l<=r){
            // mid nikalo
            long long mid=l+(r-l)/2;

            // ab check if mid se chhote kitne ugly nos hai 
            
            long long val=check(mid);
            if(val>=n){
                // means zyada ugly numbers hai mid se, so for n th ugly no we need to check in left side, go left
                r=mid-1;
            }
            else{
                // means current mid ke kam ugly nos hai iss range me [1,val] me, ie if 14 th ugly no chahiye tha toh mid tak me bass 5 ugly nos hai, check right for better ans
                l=mid+1;
            }
        }

        // we here means exactly n th bande par baithe honge apan, it will be in left wala idx since upar logic me val==n tak me r ko change karre, means l tak me n th ugly no hoga whahi bhej do
        return (int)l;
        
    }
};