class Solution {
public:
    string resultingString(string s) {
        // stack me daalte jayenge characters, and agar top wala character and
        // current character are consecutive, then unn dono ko nai lenge, other
        // wise stack me push and continue

        stack<char> st;

        // stack me sirf wahi characters bharenge jo consecutive nai hai, agar
        // consecutive nikla kuch toh alag kar dena stack se bhi

        for (auto it : s) {
            // agar stack is empty then push character and continue
            if (st.empty()) {
                st.push(it);
                continue;
            } else {
                // we here means koi toh character hai and stack isnt empty

                // compare current character and stack top wala character, if
                // these are consecutive then remove both, otherwise add current
                // character to stack

                // current ka idx is
                int idx = it - 'a';
                // peeche wale ka idx is
                int prev = st.top() - 'a';

                // check if these 2 are consecutive, toh these will be
                // consecutive if abs(idx-prev)==1, since tabhi consecutive
                // honge characters like "ab","xy" etc lekin we are given ki
                // "az" are also valid consecutive characters, toh for "az" diff
                // will be abs(25-0)=25, meaning ye case alag se leke chalna
                // padega

                // toh overall if abs(idx-prev)=1 tab valid hai as well as
                // abs(idx-prev)=25 is also valid (since "az","za" wale ko
                // accomodate karne ke liye)

                if (abs(prev - idx) == 1 || abs(prev - idx) == 25) {
                    // inn dono case me characters are consecutive, hence
                    // current character nai dalenge stack me, also stack top
                    // wala character bhi consider nai hoga, since stack top
                    // wala and current char consecutive hai toh dono alag karne
                    // padenge total ans se, hence stack se pop kardo

                    st.pop();

                } else {
                    // we here means ki stack top wala and current char are not
                    // consecutive, toh current char ko bhi stack me daal do
                    st.push(it);
                }
            }
        }

        // we here means stack me bass ab saare non conecutive wale characters bhare pade hai, nikal kar ans bana kar bhej do

        // remember ki stack se reverse order me aayenge characters, toh end me reverse kar dena string ko before sending ans

        string ans="";

        while(!st.empty()){
            ans+=st.top();
            st.pop();
        }

        reverse(ans.begin(),ans.end());

        return ans;
    }
};