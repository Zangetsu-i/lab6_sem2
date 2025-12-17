#include <iostream>
#include <vector>
#include <string>

// Количество способов разбить строку s на ровно K частей так,
// чтобы каждая часть была равна одному из codes[].
// Возвращаем 0, 1 или 2 (2 означает "2 и более", чтобы не раздувать числа).
int countWaysExactK(const std::string &s, const std::vector<std::string> &codes, int K)
{
    const int L = static_cast<int>(s.size());
    //создаём двумерный массив и инициализируем его нулями
    std::vector<std::vector<int>> dp(L + 1, std::vector<int>(K + 1, 0));

    dp[0][0] = 1;

    for (int pos = 0; pos <= L; ++pos)
    {
        for (int used = 0; used <= K; ++used)
        {
            int cur = dp[pos][used];

            if (cur == 0)
                continue;
            if (used == K)
                continue;

            for (const std::string &c : codes)
            {
                const int len = static_cast<int>(c.size());

                if (pos + len <= L && s.compare(pos, len, c) == 0)
                {
                    int &cell = dp[pos + len][used + 1];
                    cell += cur;
                    if (cell > 2)
                        cell = 2; // больше 1 нам не важно
                }
            }
        }
    }
    return dp[L][K];
}

int main()
{
    std::cout << "Ввод:\n";
    int N, K;
    
    // Читаем N и K согласно формату из условия
    std::cin >> N >> K;
    
    if (N < 2 || N > 10 || K < 2 || K > 6)
        return 0;

    std::vector<std::string> codes(N);
    for (int i = 0; i < N; ++i)
    {
        std::cin >> codes[i];
    }

    long long answer = 0;

    // Перебор всех слов длины K над алфавитом {0..N-1}
    // Всего N^K, при N<=10, K<=6 максимум 1_000_000.
    std::vector<int> word(K, 0);
    while (true)
    {
        // "Зашифровать слово": склеиваем шифры букв
        std::string enc;
        for (int i = 0; i < K; ++i)
            enc += codes[word[i]];

        // "Однозначно расшифровать" среди слов длины K:
        // число разбиений enc на K кодов должно быть ровно 1.
        if (countWaysExactK(enc, codes, K) == 1)
            ++answer;

        // Следующее слово (как число в системе счисления base N)
        int p = K - 1;
        while (p >= 0 && word[p] == N - 1)
        {
            word[p] = 0;
            --p;
        }
        if (p < 0)
            break;
        ++word[p];
    }

    std::cout << "Вывод:\n";
    std::cout << answer << std::endl;
    return 0;
}