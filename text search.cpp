#include<iostream>
#include<vector>
#include<string>
using namespace std;
void bruteForce(string text,string pattern)
{
    int n=text.length();
    int m=pattern.length();
    bool found=false;
    cout<<"\nBrute Force Matches at positions: ";
    for(int i=0;i<=n-m;i++)
    {
        int j;
        for(j=0;j<m;j++)
        {
            if(text[i+j]!=pattern[j])
            {
                break;
            }
        }
        if(j==m)
        {
            cout<<i<<" ";
            found=true;
        }
    }
    if(!found)
    {
        cout<<"No Match Found";
    }
}
void computeLPS(string pattern,vector<int>&lps)
{
    int len=0;
    lps[0]=0;
    int i=1;
    while(i<pattern.length())
    {
        if(pattern[i]==pattern[len])
        {
            len++;
            lps[i]=len;
            i++;
        }
        else
        {
            if(len!=0)
            {
                len=lps[len-1];
            }
            else
            {
                lps[i]=0;
                i++;
            }
        }
    }
}
void KMP(string text,string pattern)
{
    int n=text.length();
    int m=pattern.length();
    vector<int>lps(m);
    computeLPS(pattern,lps);
    int i=0;
    int j=0;
    bool found=false;
    cout<<"\nKMP Matches at positions: ";
    while(i<n)
    {
        if(pattern[j]==text[i])
        {
            i++;
            j++;
        }
        if(j==m)
        {
            cout<<i-j<<" ";
            found=true;
            j=lps[j-1];
        }
        else if(i<n && pattern[j]!=text[i])
        {
            if(j!=0)
            {
                j=lps[j-1];
            }
            else
            {
                i++;
            }
        }
    }
    if(!found)
    {
        cout<<"No Match Found";
    }
}
int main()
{
    string text;
    string pattern;
    cout<<"Enter Text: ";
    getline(cin,text);
    cout<<"Enter Pattern: ";
    getline(cin,pattern);
    bruteForce(text,pattern);
    KMP(text,pattern);
    return 0;
}