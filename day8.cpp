#include <iostream>
#include <string>

using namespace std;

string part1(string seed, int start, int len)
{
    string extension = seed;
    int count = 0;
    while (extension.length() < start + len)
    {
        string sub = extension.substr(count, count + 1);
        reverse(sub.begin(), sub.end());
        extension = extension + sub;
        count++;
    }
    
    string result = extension.substr(start - 1, len);

    return result;
}

long long getLength(long long k, long long seed_len)
{
    return seed_len + k * (k + 1) / 2;
}

char getChar(string seed, long long pos)
{
    long long seed_len = seed.length();
    while (pos >= seed_len)
    {
        // binary search to find location of the requested pos
        long long left = 1;
        long long right = 1;

        // move right pointer forward in x2 speed
        while (getLength(right, seed_len) <= pos)
        {
            right *= 2;
        }

        while (left < right)
        {
            long long mid = (left + right) / 2;

            if (getLength(mid, seed_len) > pos)
            {
                right = mid;
            } else
            {
                left = mid + 1;
            }
        }

        long long k = left;
        // find previous iteration
        long long prev_len = getLength(k - 1, seed_len);
        // find offset
        long long offset = pos - prev_len;
        // map pos to the original seed length
        pos = 2 * k - 2 - offset;
    }

    return seed[pos];
}

string part2(string seed, long long start, int len)
{
    string result;
    start += 100000000000000LL;

    for (int i = 0; i < len; i++)
    {
        long long pos = start - 1 + i;
        result += getChar(seed, pos);
    }

    return result;
}

int main()
{
    string seed;
    int start;
    int len;
    
    cin >> seed >> start >> len;
    cout << part1(seed, start, len) << endl;
    cout << part2(seed, start, len) << endl;
}