#include <iostream>   // For input/output
#include <string>     // For using string
using namespace std;

// Enum for game genres
enum Genre { Action, Adventure, RPG, Strategy };

// Struct for developer information
struct DeveloperInfo { 
    string name;       // Developer name
    int year;          // Release year
};

// Struct for discount information
struct DiscountInfo { 
    float percent;     // Discount amount (either % or fixed)
    bool isPercent;    // True = percentage, False = fixed value
};

class Game {
private:
    string name;               // Game name
    float price;               // Game original price
    Genre genre;               // Game genre (enum)
    DeveloperInfo details;     // Developer info (struct)
    DiscountInfo discount;     // Discount info (struct)

public:
    static int gameCount;      // Static variable: counts total games created

    // Constructor: initializes a game object
    Game(string n, float p, Genre g) {
        name = n;              // Set game name
        price = p;             // Set game price
        genre = g;             // Set game genre
        details.name = "Unknown"; // Default developer name
        details.year = 0;         // Default release year
        discount.percent = 0;     // Default no discount
        discount.isPercent = true; // Default discount type = percentage
        gameCount++;              // Increase game count when a new game is created
    }

    // Set developer info
    void setDeveloper(string dev, int year) {
        details.name = dev;     // Set developer name
        details.year = year;    // Set release year
    }

    // Set discount info
    void setDiscount(float percent, bool isPercent) {
        if (percent >= 0) {             // Ensure discount is not negative
            discount.percent = percent; // Set discount amount
            discount.isPercent = isPercent; // Set discount type
        }
    }

    // Getter: return price
    float getPrice() const { 
        return price; 
    }

    // Getter: return game name
    string getName() const { 
        return name; 
    }

    // Calculate final price after discount
    float getFinalPrice() const {
        if (discount.isPercent) {  // If discount is percentage
            return price - (price * discount.percent / 100.0f);
        } else {                   // Fixed discount value
            return price - discount.percent;
        }
    }

    // Display game info
    void show() const {
        cout << "\n--- Game Info ---\n";
        cout << "Name: " << name << endl;
        cout << "Price: " << price << endl;

        cout << "Genre: ";
        switch (genre) {           // Print genre name
            case Action:   cout << "Action"; break;
            case Adventure: cout << "Adventure"; break;
            case RPG:       cout << "RPG"; break;
            case Strategy:  cout << "Strategy"; break;
        }

        cout << endl;
        cout << "Developer: " << details.name 
             << " (" << details.year << ")\n";

        cout << "Final Price: " << getFinalPrice() << endl;
    }
};

// Initialize static variable
int Game::gameCount = 0;

int main() {
    // Create first game
    Game g1("GTA V", 600, Action);
    g1.setDeveloper("Rockstar", 2013);
    g1.setDiscount(20, true);   // 20% discount
    g1.show();

    // Create second game
    Game g2("Cyberpunk", 900, RPG);
    g2.setDeveloper("CD Projekt", 2020);
    g2.setDiscount(150, false); // 150 fixed discount
    g2.show();

    // Show total games created
    cout << "\nTotal Games created: " << Game::gameCount << endl;

    return 0;
}

