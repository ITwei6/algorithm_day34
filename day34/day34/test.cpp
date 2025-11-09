int lengthOfLongestSubstring(string s)
{
    int len = 0;
    //利用一个hash表来记录枚举的子串中字符出现的个数
    char hash[128];
    for (int left = 0, right = 0; right < s.size(); right++)
    {
        //首先进窗口
        char in = s[right];
        hash[in]++;
        //判断----
        while (hash[in] > 1)
        {
            //如果出现重复的，则需要出窗口,在出之前更新一下结果
            char out = s[left];
            hash[out]--;
            left++;
        }
        //如果没有出现重复的元素则长度加一
        len = max(right - left + 1, len);
    }
    return len;
}
bool issame(int* hash1, int* hash2)
{
    for (int i = 0; i < 26; i++)
    {
        if (hash1[i] != hash2[i])return false;
    }
    return true;
}
vector<int> findAnagrams(string s, string p)
{
    int hash1[26];
    int hash2[26];
    vector<int>ret;
    for (auto& ch : p)hash2[ch - 'a']++;

    for (int left = 0, right = 0; right < s.size(); right++)
    {
        //进窗口
        char in = s[right];
        hash1[in - 'a']++;
        //判断
        if ((right - left + 1) == p.size())
        {
            //出窗口之前判断是否是异位词
            if (issame(hash1, hash2))
                ret.push_back(left);
            //出窗口
            char out = s[left];
            cout << "出窗口：" << out << endl;
            hash1[out - 'a']--;
            left++;
        }
    }
    return ret;
}
string minWindow(string S, string T)
{
    if (T.size() > S.size())return "";
    int index = -1, len = 10000;
    unordered_map<char, int>hash1;
    unordered_map<char, int>hash2;
    for (auto& ch : T)hash2[ch]++;
    int count = 0;//统计滑动窗口中有效字符串的个数
    for (int left = 0, right = 0; right < S.size(); right++)
    {
        //进窗口
        char in = S[right];
        hash1[in]++;
        //进窗口后判断一下进去的是否是有效的字符
        if (hash1[in] <= hash2[in])count++;
        //然后判断当前是否正好是一个覆盖子串
        while (count == T.size())
        {
            cout << right - left + 1;
            //刚好是一个覆盖子串则就要更新结果
            if (right - left + 1 < len)
            {
                index = left;
                len = right - left + 1;
            }
            //更新完结果后就出窗口
            char out = S[left];
            //在出之前判断出的元素是否是有效的元素
            if (hash1[out] <= hash2[out])count--;
            hash1[out]--;
            //如果不是有效的元素，则那么直接left++
            left++;
            //持续的left++直到当前不是一个覆盖子串，则right就往后走
        }
    }
    if (index == -1 && S != T)return "";
    return S.substr(index, len);
}