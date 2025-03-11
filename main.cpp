#include "Book.h"
#include "User.h"
#include <iostream>
#include <fstream>
#include <SFML/Graphics.hpp>
#include <random>
#include <chrono>
#include <unordered_map>
using namespace sf;
using namespace std;

vector<User> users;
unordered_map<string, Book> books;
vector<Book> swipedList;
vector<Book> tbrList;

/**
 * @brief Creates and account for a user and adds it to the user vector
 * 
 */
void createAccount();
/**
 * @brief Create all the Books object
 * 
 */
void createBooks();

/**
 * @brief renders the graphics used for the program
 * 
 */
void render();
/**
 * @brief creates all the users
 * 
 */
void createUsers();
/**
 * @brief creates the list of books to be swiped on
 * 
 */
void createSwipedList();
/**
 * @brief change the current book
 * 
 */
void changeBook();
/**
 * @brief displays the book choosing screen
 * 
 * @param title 
 * @param author 
 * @param genres 
 * @param descriprion 
 * @param published 
 * @param rating 
 * @param window 
 * @param books2 
 */
void displayBook(Text& title, Text& author, Text& genres, Text& descriprion, Text& published, Text& rating, RenderWindow& window, Sprite& books2, double& sizeBookx, double& sizeBooky);

int main(){
    createBooks();
    createSwipedList();
    render();
    
}

void render(){
    // creates the window
    RenderWindow window(VideoMode(1250, 1250), "TTL");
    
    //creates the texture of the checkmark
    Texture check;
    check.loadFromFile("data\\yes.png");
    // creates the sprite to be drawn
    Sprite yes;
    // sets the texture to be used
    yes.setTexture(check);
    // sets the position
    yes.setPosition(Vector2f(900, 350));
    // scales it to a certain size
    yes.setScale(1.5, 1.5);

    // creates the texture for the x
    Texture refuse;
    refuse.loadFromFile("data\\no.png");
    // creates the no sprite
    Sprite no;
    // sets the texture
    no.setTexture(refuse);
    // sets the position
    no.setPosition(Vector2f(5, 350));
    // sets the scale
    no.setScale(1.5, 1.5);

    // sets all the variables to bw drawn in the program
    Sprite books2;
    Text title;
    Text authors;
    Text genre;
    Text descriprion;
    Text published;
    Text rating; 
    // saves the size of the book image
    double sizeBookx;
    double sizeBooky;
    // creates a variable to check if the book is selected
    bool isSelected = false;

    // stes the position outside of the loop so it can be dragged
    books2.setPosition(425, 250);
    // creates a event variable to log events
    Event event;

    Color windowColor(195, 175, 240);
    int red = 195;
    int green = 175;
    int blue = 240;
    while(window.isOpen()){
        // sets the color of the screen
        window.clear(windowColor);        
        // displays the book data on the screen
        displayBook(title, authors, genre, descriprion, published, rating, window, books2, sizeBookx, sizeBooky);


        if(!isSelected){
            if(red != 195 || green != 175 || blue != 240){
                if(red > 195)
                    red -=5;

                if(red < 195)
                    red +=5;
                
                if(green > 175)
                    green -=5;
                
                if(green < 175)
                    green += 5;
                
                if(blue > 240)
                    blue -=5;
                
                if(blue < 240)
                    blue += 5;
            
                windowColor = Color(red,green,blue);
            }
        }


        // checks to see if the book is selected
        if(isSelected){
            // draws the x and checkmark
            window.draw(yes);
            window.draw(no);

            // makes the book move to the position of the mouse so it can be dragged
            books2.setPosition(Mouse::getPosition(window).x - sizeBookx/2, Mouse::getPosition(window).y - sizeBooky/2);

            // makes sure the book can only move between some bounds
            if(books2.getPosition().x < 0)
                books2.setPosition(0, books2.getPosition().y);
            if(books2.getPosition().y < 0)
                books2.setPosition(books2.getPosition().x, 0);
            if(books2.getPosition().y + sizeBooky > 800)
                books2.setPosition(books2.getPosition().x, 800 - sizeBooky);
            if(books2.getPosition().x + sizeBookx > window.getSize().x)
                books2.setPosition(window.getSize().x - sizeBookx, books2.getPosition().y);
            
            if(Mouse::getPosition(window).x >= (425 + sizeBookx)){
                if(red != 0 || green != 255 || blue != 0){
                    red -= 5;
                    green += 5;
                    blue -= 5;

                    if(blue < 0)
                        blue = 0;
                    if (red < 0)
                        red = 0;
                    if(green > 255)
                        green = 255;

                    windowColor = Color(red, green, blue);

                }
            }

            else if(Mouse::getPosition(window).x <= 425){
                if(red != 255 || green != 0 || blue != 0){
                    red += 5;
                    green -= 5;
                    blue -= 5;

                    if(blue < 0)
                        blue = 0;
                    if (green < 0)
                        green = 0;
                    if(red > 255)
                        red = 255;

                    windowColor = Color(red, green, blue);

                }
            
            }
            else{
                if(red != 195 || green != 175 || blue != 240){
                    if(red > 195)
                        red -=5;

                    if(red < 195)
                        red +=5;
                    
                    if(green > 175)
                        green -=5;
                    
                    if(green < 175)
                        green += 5;
                    
                    if(blue > 240)
                        blue -=5;
                    
                    if(blue < 240)
                        blue += 5;
                
                    windowColor = Color(red,green,blue);
                }
            }
        }

        // displayes the window
        window.display();

        // checks the events
        while(window.pollEvent(event)){
            // if the window close button is press close the window
            if(event.type == Event::Closed){
                window.close();
            }

            if(event.type == Event::KeyPressed){
                // if esc is pressed close the window
                if(event.key.code == Keyboard::Escape){
                    window.close();
                }
            }

            if (event.type == Event::MouseButtonPressed){
                // if the left mouse button is pressed and the book is clicked set is selected to true
                if(event.mouseButton.button == Mouse::Left){
                    if (Mouse::getPosition(window).x >= books2.getPosition().x 
                    && Mouse::getPosition(window).x <= ((sizeBookx) + books2.getPosition().x)
                    && Mouse::getPosition(window).y >= books2.getPosition().y 
                    && Mouse::getPosition(window).y <= ((sizeBooky) + books2.getPosition().y)){
                        isSelected = true;
                    }
                }
            }

            if (event.type == Event::MouseButtonReleased){
                // if the left mouse button is released set isSelected to false and the book image back to the normal spot
                if(event.mouseButton.button == Mouse::Left){

                    if(Mouse::getPosition(window).x >= yes.getPosition().x   && Mouse::getPosition(window).x <= (yes.getPosition().x + (check.getSize().x * 1.5)) && isSelected){
                        tbrList.push_back(swipedList.at(swipedList.size() - 1));
                        changeBook();
                        cout << tbrList.size() << endl;
                    }

                    if(Mouse::getPosition(window).x >= no.getPosition().x && Mouse::getPosition(window).x <= (yes.getPosition().x + (refuse.getSize().x * 1.5)) - 900 && isSelected){
                        changeBook();
                    }

                    isSelected = false;
                    books2.setPosition(425, 250);
                }
            }
        }

    }

}

void createAccount(){

    // creates a random object to create a user ID
    mt19937 mt(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> randNum(1, 1000000);
    ifstream fIn("users\\logButton.txt"); 
    int id;
    string id1;
    // the loop checks to see if the Id is already in use
    do{
        // if the file with the users ID does not exist then the ID is not in use
        fIn.close();
        id = randNum(mt);
        id1 = to_string(id);
        fIn.open("users\\" + id1 + ".txt");
        // checks to see if the file exists
        if(fIn.fail()){
            fIn.close();
            break;
        }
    }while(!fIn.fail());
    
    // opens the output to a username file that saves every username
    ofstream fOut("users\\usernames.txt", fstream::app);
    fIn.open("users\\usernames.txt");

    if(fIn.fail() || fOut.fail()){
        return;
    }

    string username;
    bool repeat;
    string temp;

    do{
        // takes the user inputted username
        repeat = false;
        cout << "What will be your username? ";
        cin >> username;

    while(!fIn.eof()){
        fIn >> temp;
        // if that username is taken in the username file then make them print a new one
        if(temp == username){
            repeat = true;
            cout << "That username is taken. Enter a new one" << endl;
            break;
        }
    }


    }while(repeat);
    // closes the file
    fIn.close();
    // add the username to the usernames file
    fOut << username << endl;
    fOut.close();
    // opens the file that stores all the ids
    fOut.open("users\\users.txt", fstream::app);

    if(fOut.fail())
        return;
    // adds the new users id to that file
    fOut << id1 << endl;

    fOut.close();
    // creates a password for the user.
    string password;
    cout << "What will be your password? ";
    cin >> password;
    // creates a path to the users specific file
    string path = "users\\" + id1 + ".txt";
    fOut.open(path, fstream::app);

    if(fOut.fail())
        return;
    // creates empty book and reviews vectors to make a user
    vector<Book> books1;
    uniform_int_distribution<int> randum(1, 10);
    int amountBooks = randum(mt);

    uniform_int_distribution<int> randB(1, books.size());

    for(int i = 0; i < amountBooks; i++){
        books1.push_back(books.at(to_string(randB(mt))));
    }
    // creates a user
    User user(username, password, id1, books1);
    // adds the user data to the file
    string idl = "";
    for(Book bok : user.getTbrList()){
        idl += bok.getId() + "\\";
    }
    // removes the last back slash
    idl.pop_back();
    fOut << "username:" << username << "\n" << "password:" << password << "\n" << "userId:" << id1 << "\n" << "Books:" << idl << endl;
    // adds the user to the global user list
    users.push_back(user);
}

void createBooks(){
    // opens the file
    ifstream fIn("data\\data.csv");
    // checks to see if the file exists
    if (fIn.fail()){
        cerr << "Program failed to open books" << endl;
        return;
    }
    // create a count that becomes the books id
    int count = 1;
    // creates the line variable
    string line;
    char tempC;
    while(!fIn.eof()){
        // gets all the charactes in a string so the spaces are stored
        tempC = fIn.get();
        // if its not a new line add charactes to the string
        if(tempC != '\n'){
            line += tempC;
        }
        
        else{
            // when the line ends start working through the line to make a book
            // create an Id to identify the book
            string id = to_string(count);
            // move through the line to find the title of the book
            line  = line.substr(line.find(',') + 1, line.length());
            line  = line.substr(line.find(',') + 1, line.length());

            // save the title
            string title = line.substr(0, line.find(','));

            // if the title has quotes get to the next quote so the other commas dont alter the process
            if (title.find('\"') != string::npos){
                line = line.substr(line.find("\"") + 1);
                title = line.substr(0, line.find('\"'));
                line = line.substr(line.find("\"") + 1);
            }
            
            // move on to the next collum
            line  = line.substr(line.find(',') + 1);
            // if the next collum has quotes move through it correctly to get the author
            if(line.find("\"") == 0){
                line = line.substr(1);
                line = line.substr(line.find("\""));
            }

            // move on to the author collum
            line  = line.substr(line.find(',') + 1);
            // save the author
            string author = line.substr(0, line.find(','));
            // if the author has quotes move through it correctly so not to mess with other commas in the collum
            if (author.find('\"') != string::npos){
                line = line.substr(line.find("\"") + 1);
                author = line.substr(0, line.find('\"'));
                line = line.substr(line.find("\"") + 1);
            }
            // move to the genres collum
            line  = line.substr(line.find(',') + 1);
            // save the genres and if it has quotes moce through it correctly not to mess with other commas 
            string genres = line.substr(0, line.find(','));
            if (genres.find('\"') != string::npos){
                line = line.substr(line.find("\"") + 1);
                genres = line.substr(0, line.find('\"'));
                line = line.substr(line.find("\"") + 1);
            }
            // move on to the link of the image
            line  = line.substr(line.find(',') + 1);
            // save the link of the image
            string img = line.substr(0, line.find(','));
            // move on to the description
            line  = line.substr(line.find(',') + 1);
            // save the description
            string description = line.substr(0, line.find(','));
            // if the description has quotes move on through it correctly
            if (description.find('\"') != string::npos){
                line = line.substr(line.find("\"") + 1);
                description = line.substr(0, line.find_last_of('\"'));
                line = line.substr(line.find_last_of("\"") + 1);
            }
            // move on to the published date
            line  = line.substr(line.find(',') + 1);

            // save the published date
            string publishedDate = line.substr(0, line.find(','));
            // move on to the rating
            line  = line.substr(line.find(',') + 1);
            // save the rating
            string rating = line.substr(0, line.find(','));

            // if the books doesn't have a rating save it as zero if it does make the string a double and save it as so
            double rRating = 0;
            if (rating != ""){
                rRating = stod(rating);
            }
            
            // create a book object to be stored
            Book book(id, title, author, genres, img, description, publishedDate, rRating);
            // insert the book into a list using the ID as an identifier 
            books.insert({book.getId(), book});
            // change the count so that the id of the book changes
            count++;
            // reset the line so the program can run again
            line = "";
        }
    }
    // output process done so that I'm alerted that all the books have been stored
    cout << "Process done" << endl;
}

void createUsers(){
    // creates the list that will hold all ids
    vector<string> ids;
    //opens the files with the ids
    ifstream fIn("users\\users.txt");
    // checks to see if it worked
    if(fIn.fail()){
        cerr << "File does not exist" << endl;
        return;
    }
    // makes a string to take in the ids in the file and adds them to the list
    string dentity = "";
    while(!fIn.eof()){
        fIn >> dentity;
        ids.push_back(dentity);
    }
    // closes the file and removes the last item because it is a repeat
    fIn.close();
    ids.pop_back();
    // creates the variables for the users
    string userName;
    string passWord;
    string bookings;
    vector<Book> tobrList;

    for(string id : ids){
        //  opens the files for the users
        fIn.open("users\\" + id + ".txt");
        // checks to see if it worked
        if(fIn.fail()){
            return;
        }
        // sets all the variables equal to their values
        fIn >> userName;
        // cleans the data
        userName = userName.substr(userName.find(':') + 1);
        fIn >> passWord;
        // cleans the data
        passWord = passWord.substr(passWord.find(':') + 1);
        fIn >> bookings;
        fIn >> bookings;
        // makes a string to hold the book ids
        string booker = "";
        // cleans the data
        bookings = bookings.substr (bookings.find(':') + 1);
        // sets the variable equal to a book id and then adds the book it corresponds to, to the book list
        for(char c : bookings){
            booker += c;
            if(c == '\\'){
                booker.pop_back();
                tobrList.push_back(books.at(booker));
                booker = "";
            }
        }
        // if theres only one book make sure it's added to the list
        if(booker.find('\\') == string::npos){
            tobrList.push_back(books.at(booker));
        }
        // close the file and create the user
        fIn.close();
        User user(userName, passWord, id, tobrList);
        // adds the user to the user file
        users.push_back(user);
        // shows a list of every user added
        cout << user.getUsername() << endl;
    }
    // says all the users were created
    cout << "Users Created" << endl;
}

void createSwipedList(){
    // gets the random system ready to generate random books
    mt19937 mt(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> randInt(1, books.size());
    // the variable used to store the id of the book to be added
    int id;
    // the variable to see if the book should be added
    bool add = true;
    // the loop will run until swiped list has 10 books
    while(swipedList.size() != 10){
        // sets the id to a random id
        id = randInt(mt);
        // checks to see if the book is not a duplicate
        for(Book key : swipedList){
            if (id == stod(key.getId()))
                add = false;
        }
        // adds the book if its not
        if(add)
            swipedList.push_back(books.at(to_string(id)));
        // resets the add variable so the loop runs again
        add = true;
    }
    // printed to show if the book list is done being created
     cout << "Book list created " << swipedList.size() << endl;    
}

void displayBook(Text& title, Text& authors, Text& genre, Text& descriprion, Text& published, Text& rating, RenderWindow& window, Sprite& books2, double& sizeBookx, double& sizeBooky){
    // creates an image to reference the size
    Texture bookCover1;
    bookCover1.loadFromFile("data\\noImage.jpg");
    bookCover1.setSmooth(true);
    // gets the size of the image
    double width = bookCover1.getSize().x;
    double height = bookCover1.getSize().y;
    // creates the variables for the scale
    double scaleX = 0;
    double scaleY = 0;
    // creates the image that will be used as the book cover
    Texture bookCover;
    bookCover.loadFromFile("data\\bookCover.png");
    bookCover.setSmooth(true);
    // gets the scale of the reference size to the image size
    scaleX = width / bookCover.getSize().x;
    scaleY = height / bookCover.getSize().y;
    // multiplies the scale we want to use to the scake of the images
    scaleX *= 1.5;
    scaleY *= 2;
    // creates a sprite to draw into the window
    books2.setTexture(bookCover);
    // resizes the images
    books2.setScale(scaleX,scaleY);

    sizeBookx = scaleX * bookCover.getSize().x;
    sizeBooky = scaleY * bookCover.getSize().y;

    //draws the book cover
    window.draw(books2);
    // creates a font to be used in the text
    Font ariel;
    ariel.loadFromFile("data\\arial.ttf");
    // creates the title text
    
    //sets the font
    title.setFont(ariel);
    //sets the character color
    title.setFillColor(Color::White);
    //sets the character out line color
    title.setOutlineColor(Color:: Black);
    // sets the thickness of the outline to bold the text a little
    title.setOutlineThickness(5);
    // sets the character size larger to make it stick out
    title.setCharacterSize(40);
    // sets the string to the title
    title.setString(swipedList.at(swipedList.size() - 1).getTitle());
    // sets the position
    title.setPosition(Vector2f(books2.getPosition().x, 100));

    // creates the author text object

    // sets the font
    authors.setFont(ariel);
    // sets the charcter size
    authors.setCharacterSize(25);
    // sets the font color
    authors.setFillColor(Color::Black);
    // sets the string
    authors.setString("By: " + swipedList.at(swipedList.size() - 1).getAuthor());
    // sets the position
    authors.setPosition(Vector2f(books2.getPosition().x, 150));

    // creates the genre text object
    
    // sets the font
    genre.setFont(ariel);
    // sets the character size
    genre.setCharacterSize(25);
    // sets the font color
    genre.setFillColor(Color::Black);
    // sets the string to the genre
    genre.setString("Genres: " + swipedList.at(swipedList.size() - 1).getGenres());
    // sets the position
    genre.setPosition(Vector2f(books2.getPosition().x, 183));
    
    // creates the description vaariable
      
    // sets the font
    descriprion.setFont(ariel);
    // makes the font color black
    descriprion.setFillColor(Color::Black);
    // sets the position to below the book image
    descriprion.setPosition(Vector2f(10, 800));
    // makes the font smaller because it has more to fit
    descriprion.setCharacterSize(19);

    // gets the string to be manipulated
    string des = "Description: " + swipedList.at(swipedList.size() - 1).getDescription();
    // gets it's size
    int lineBreaks = des.size() * 19;
    // finds the amount of line breaks needed
    lineBreaks = round((lineBreaks + 38) /window.getSize().x);
    // if the size is less than the size of the window get 0 line breaks
    if((des.size() * 19) <= window.getSize().x){
        lineBreaks = 0;
    }
    // makes a variable to hold all of the breaks
    vector<int> breaks;
    // adds all of the breaks to the vector
    for(int i = 1; i <= lineBreaks; i++){
        breaks.push_back(((des.size())/lineBreaks) * i);
    }
    // sets a count so that only every other indent is used
    int count = 1;
    // loops through every break
    for(int brek : breaks){
        if (count % 2 == 0)
            // gets the last two words before the break and inserts the new line before them, then adds back the rest of the description
            des = des.substr(0, des.substr(0,des.substr(0, brek).find_last_of(" ")).find_last_of(" ")) + "\n" + des.substr(des.substr(0,des.substr(0, brek).find_last_of(" ")).find_last_of(" ") + 1);
        count++;
    }
    // sets the string of the desription
    descriprion.setString(des);

    // creates the published text object

    // sets the font
    published.setFont(ariel);
    // sets the character size to larger to be more interesting
    published.setCharacterSize(40);
    // sets the font color
    published.setFillColor(Color:: Black);
    // sets the outline thickness
    published.setOutlineThickness(5);
    // sets th outline color to be more interesting
    published.setOutlineColor(Color::White);
    // sets the string
    published.setString("Published: " + swipedList.at(swipedList.size() - 1).getPublishedDate());
    // sets the position
    published.setPosition(Vector2f(100, books2.getPosition().y));

    // creates the text object
    // sets the font
    rating.setFont(ariel);
    // sets the character size to create symmetry
    rating.setCharacterSize(40);
    // sets the fill color to have symmetry
    rating.setFillColor(Color:: Black);
    // sets the outline thickness for symmetry
    rating.setOutlineThickness(5);
    // outline color for symmetry
    rating.setOutlineColor(Color:: White);
    // sets the string and removes all the extra zeros
    rating.setString("Rating: " + to_string(swipedList.at(swipedList.size() - 1).getRating()).substr(0, 4) + "/5");
    // sets the position to the right of the book
    rating.setPosition(Vector2f(825, books2.getPosition().y));

    // draws all of the text objects on the window
    window.draw(title);
    window.draw(authors);
    window.draw(genre);
    window.draw(descriprion);
    window.draw(published);
    window.draw(rating);

    

}

void changeBook(){
    swipedList.pop_back();

    if(swipedList.size() == 0){
        createSwipedList();
    }
}
