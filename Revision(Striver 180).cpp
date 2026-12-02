 LC 169 
  //Brute Sorting
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        return nums[n/2];
    }
};

//Better using map
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int n  = nums.size();
        unordered_map<int,int> mp;
        for(auto it : nums){
            mp[it] ++;
        }
        int nn = n/2;
        for(auto it : mp){
            if(nn < it.second){
                return it.first;
            }
        }
        return -1;
    }
};

//Optimal using voting moore algo
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        // This logic is called Moore's Voting Algorithm.
        // The idea is simple: if an element appears more than n/2 times, 
        // it will survive even if all other different elements cancel its votes.

        // first we will take 2 variables, one for count and one for the element itself
        int c = 0; 
        int el;    
        
        for(int i = 0; i < nums.size(); i++){
            // if count becomes 0, it means all the previous elements cancelled each other out.
            // so we make the current element our new candidate and give it 1 vote.
            if(c == 0){
                el = nums[i];
                c++;
            }
            // if we see the same element again, we support it and increase the count.
            else if(nums[i] == el){
                c++;
            }
            // if we see a different element, it fights our candidate and decreases the count by 1.
            else{
                c--;
            }
        }
        
        // since the majority element is there more than half the time, 
        // its count will never fully stay at 0. It will be our final 'el'.
        return el;
    }
};

LC 53 
//Brute force
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int maxsum = INT_MIN;
      //Trying out all possible ways all
        for(int i=0;i<nums.size();i++){
            int sum = 0;
            for(int j=i;j<nums.size();j++){
                sum += nums[j];
                maxsum = max(maxsum,sum);
            }
        }
        return maxsum;
    }
};

//most optimal Kdane 
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int maxsum = INT_MIN;
        int sum = 0;
        for(int i=0;i<nums.size();i++){
            sum += nums[i];
            maxsum  = max(maxsum,sum);
            if(sum < 0){
                sum = 0;
            }
        }
        return maxsum;
    }
};

LC 229
//There is one small mathmatical intepretation i am getting suppose we have to n/x total majority elements like in question if it is given if any number is present more than n/3 times then it is majority elemnt so max majority element possible in that case is 2 similarly if n/4 then 3 n/2 then 1.
class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        vector<int> ans;
        int n = nums.size();
        unordered_map<int,int> mp;
        int mini = n/3 + 1;
        for(auto it : nums){
            mp[it]++;
        }
        for(auto it : mp){
            if(it.second >= mini){
                ans.push_back(it.first);
            }
            if(ans.size() >= 2){
                break;
            }
        }
        sort(ans.begin(),ans.end());
        return ans;
    }
};

LC 152
//optimal
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int pre = 1;
        int suff = 1;
        int n = nums.size();
        int ans = INT_MIN;
        for(int i=0;i<n;i++){

            if(pre == 0) pre = 1;
            if(suff == 0) suff = 1;

            pre *= nums[i];
            suff *= nums[n-i-1];

            ans = max(ans,max(pre,suff));
        }
        return ans;
    }
};

//Bonus 
Common Wealth Bank of Australia (OA question) suppose a n is given for example 2 and a 2d matrix is given 1 2 1st row and 2 3 2nd row so we have to find the min and max and then find the difference in between eg 1+2 = 3 absolute min 2 +3 = 5 abs difference between is 5-3 = 2
//My intutuion is sort indidvidual rows and coloums and then make a maxi add all the max elements and then make  a min and add all the minimun elemets 
#include <bits/stdc++.h>
using namespace std;
int main() {
    int maxi = 0;
    int mini = 0;
    vector<vector<int>> arr = {{1,2,3},{1,2,3},{1,2,3}};
    for(auto &it : arr){
        sort(it.begin(),it.end());
        maxi += it[arr.size() - 1];
        mini += it[0];
    }
    cout<<maxi - mini;
    return 0;
}

LC 75
//using temp array
class Solution {
public:
    void sortColors(vector<int>& nums) {
        vector<int> ans;
        int c0 = 0;
        int c1 = 0;
        int n = nums.size();
        for(int i=0;i<nums.size();i++){
            if(nums[i] == 0){
                c0++;
            }
            else if(nums[i] == 1){
                c1++;
            }
        }
        for(int i=0;i<c0;i++){
            ans.push_back(0);
        }
        for(int i=c0;i<c0+c1;i++){
            ans.push_back(1);
        }
        for(int i=c0+c1;i<n;i++){
            ans.push_back(2);
        }

        nums = ans;
    }
};

//using normal method of array asisgnment
class Solution {
public:
    void sortColors(vector<int>& nums) {
        int n = nums.size();
        int c0 = 0;
        int c1 = 0;

        for(int i=0;i<nums.size();i++){
            if(nums[i] == 0){
                c0 ++;
            }
            else if(nums[i] == 1){
                c1++;
            }
        }
        for(int i=0;i<c0;i++){
            nums[i] = 0;
        }
        for(int i=c0;i<c0+c1;i++){
            nums[i] = 1;
        }
        for(int i=c0+c1;i<n;i++){
            nums[i] = 2;
        }
    }
};

//Using the most optimal solution of dutch national flag 
class Solution {
public:
    void sortColors(vector<int>& nums) {
        //In this code we can remeber this way as the 4 reigons like the first reigon will take care of the 0s 2nd region will take care of the 1s and the last region will take care of the 2s that is high and like that we will keep on moving ahead and just to make sure we will mostly move mid only...........

        int low = 0;
        int mid = 0;
        int high = nums.size() -1;

        for(int i=0;i<nums.size();i++){
            if(nums[mid] == 0){
                swap(nums[low],nums[mid]); //making the 0s reigon
                low++;
                mid++;
            }
            else if(nums[mid] == 1){ //making the 1s reigon
                mid++;
            }
            else{
                swap(nums[mid],nums[high]);  //making the 2s reigon
                high -- ;
            }
        }
    }
};


LC 15
 class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {

        //Brute Force approach


        set<vector<int>> a;  //we make set beacuse we needed unique and we given data type as vector beause we will put the vector of our unique combination which will make the sum 0
        for(int i=0;i<nums.size();i++){
            for(int j=i+1;j<nums.size();j++){
                for(int k=j+1;k<nums.size();k++){
                    if(nums[i] + nums[j] + nums[k] == 0){
                        //This is basiclly for sorting and checking only the unique one goes inside that why we use the set
                        vector<int> temp = {nums[i],nums[j],nums[k]};
                        sort(temp.begin(),temp.end());
                        a.insert(temp);
                    }
                }
            }
        }
        vector<vector<int>> a1(a.begin(),a.end());
        return a1;
    }
};

//Optimal hoga iska with 2 pointer and sorting 
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;

        // STEP 1: Sort the array (turns it into an ordered number line)
        // This lets us use two pointers AND easily skip adjacent duplicates.
        sort(nums.begin(), nums.end());

        // STEP 2: Fix the 1st number (i), then find the other two (j, k)
        // Stop at n - 2 because we need at least 3 elements for a triplet.
        for (int i = 0; i < n - 2; i++) {

            // EARLY EXIT: Since the array is sorted, if the smallest number is > 0,
            // no combination with larger numbers can ever sum to 0.
            if (nums[i] > 0) break;

            // SKIP DUPLICATE 'i': If this 1st number was already processed, skip it
            // so we don't generate the exact same triplets again.
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            // STEP 3: Two pointers on the remaining right side [i+1 ... n-1]
            int j = i + 1;   // Left pointer (smallest remaining)
            int k = n - 1;   // Right pointer (largest remaining)

            while (j < k) {
                // MUST calculate sum INSIDE the loop so it updates as j and k move
                int sum = nums[i] + nums[j] + nums[k];

                if (sum < 0) {
                    // Sum is too small -> move left pointer right to increase sum
                    j++;
                } 
                else if (sum > 0) {
                    // Sum is too big -> move right pointer left to decrease sum
                    k--;
                } 
                else {
                    // Found a valid triplet!
                    ans.push_back({nums[i], nums[j], nums[k]});

                    // Move both pointers inward to look for new pairs
                    j++;
                    k--;

                    // SKIP DUPLICATE 'j' and 'k' (keep j < k so pointers don't cross)
                    while (j < k && nums[j] == nums[j - 1]) j++;
                    while (j < k && nums[k] == nums[k + 1]) k--;
                }
            }
        }

        return ans;
    }
};

LC 31
