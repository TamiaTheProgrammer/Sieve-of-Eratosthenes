/*******************************************************************************
* Name : sieve.cpp
* Author : Tamia Wellington
* Date : 9/19/2025
* Description : Sieve of Eratosthenes
* Pledge : I pledge my honor that I have abided by the Stevens Honor System.
******************************************************************************/
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
using namespace std;

// A simple class to find primes up to a given limit.
class PrimesSieve 
{
    public:
    // Constructor: allocate array and run the sieve
    PrimesSieve(int limit) 
    {
        limit_ = limit;
        is_prime_ = new bool[limit_ + 1];
        sieve();
    }

    // Free the memory allocated (Looking at you quiz)
    ~PrimesSieve() {
        delete[] is_prime_;
    }

    // Print the primes and some info
    void display_primes() const;

private:
    bool* is_prime_;
    int limit_;
    int num_primes_;
    int max_prime_;

    // The actual sieve algorithm
    void sieve();

    // How many digits in the number
    static int num_digits(int num);
};

// digit counter.
int PrimesSieve::num_digits(int num) {
    if (num == 0) return 1;
    int count = 0;
    while (num > 0) {
        num = num / 10;
        count = count + 1;
    }
    return count;
}

// The sieve.
void PrimesSieve::sieve() 
{
    // mark everything true first
    for (int i = 0; i <= limit_; ++i) 
    {
        is_prime_[i] = true;
    }

    // 0 and 1 are not prime and are free answers
    if (limit_ >= 0) is_prime_[0] = false;
    if (limit_ >= 1) is_prime_[1] = false;

    // We only need to try divisors up to sqrt(limit_)
    int root = (int) sqrt((double) limit_);

    for (int i = 2; i <= root; ++i) 
    {
        if (is_prime_[i]) 
        {
            // start at i*i, because smaller multiples were handled earlier
            int start = i * i;
            for (int j = start; j <= limit_; j += i) 
            {
                is_prime_[j] = false; // cross out this multiple
            }
        }
    }

    // count primes and remember the largest one
    num_primes_ = 0;
    max_prime_ = 2;
    for (int i = 2; i <= limit_; ++i) {
        if (is_prime_[i]) {
            num_primes_ = num_primes_ + 1;
            max_prime_ = i;
        }
    }
}

// The worst part. Printing the primes.
void PrimesSieve::display_primes() const {
    cout << endl;
    cout << "Number of primes found: " << num_primes_ << endl;
    cout << "Primes up to " << limit_ << ":" << endl;

    if (num_primes_ == 0) {
        cout << endl;
        return;
    }

    int max_prime_width = num_digits(max_prime_);
    int primes_per_row = 80 / (max_prime_width + 1); // from assignment tip

    // If they all fit on one line, print them separated by single spaces
    if (num_primes_ <= primes_per_row) {
        bool first = true;
        for (int i = 2; i <= limit_; ++i) {
            if (is_prime_[i]) {
                if (!first) cout << ' ';
                cout << i;
                first = false;
            }
        }
        cout << endl;
        return;
    }

    // Otherwise print rows with right-aligned numbers
    int printed = 0;
    for (int i = 2; i <= limit_; ++i) {
        if (!is_prime_[i]) continue;
        cout << setw(max_prime_width) << i;
        printed = printed + 1;
        if (printed % primes_per_row == 0) {
            cout << endl;
        } else {
            cout << ' ';
        }
    }
    //End line
    if (printed % primes_per_row != 0) cout << endl;
}

int main() {
    cout << "**************************** "
         << "Sieve of Eratosthenes" << " ****************************" << endl;
    cout << "Search for primes up to: ";

    string limit_str;
    if (!(cin >> limit_str)) { // handle EOF or no input
        cerr << "Error: Input is not an integer." << endl;
        return 1;
    }

    int limit;
    istringstream iss(limit_str);
    if (!(iss >> limit)) {
        cerr << "Error: Input is not an integer." << endl;
        return 1;
    }

    if (limit < 2) {
        cerr << "Error: Input must be an integer >= 2." << endl;
        return 1;
    }

    // create sieve object and print primes
    PrimesSieve sieve(limit);
    sieve.display_primes();

    return 0;
}