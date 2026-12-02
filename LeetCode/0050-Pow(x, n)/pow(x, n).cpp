class Solution {
public:
    double myPow(double x, int n) {
        if(n==0)
        return 1.0;
        long long binaryForm=n;
        double ans=1;
        bool negative=false;
        if(n<0)
        {
            negative=true;
            binaryForm=-binaryForm;
        }
        while(binaryForm>0)
        {
            if(binaryForm%2==1)
            {
                ans*=x;
            }
            x*=x;
            binaryForm/=2;
        }
        if(negative)
        {
            ans=1/ans;
        }
        return ans;
    }
};
