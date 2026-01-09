#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <sstream>
#include <algorithm>
#include <climits>
#include <cctype>

using namespace std;

/*
ADD_USER <username>
ADD_FRIEND <user1> <user2>
ADD_POST <username> "<content>"
LIST_FRIENDS <username>
SUGGEST_FRIENDS <username> <N>
DEGREES_OF_SEPARATION <user1> <user2>
OUTPUT_POSTS <username> <N>
END_SOCIALNET
*/



void printvec(vector<int> v){
    for(int x: v){
        cout << x << ' ';
    }

    cout << endl;
}
void printvecp(vector<pair<int,int>> vp){
    for(auto [x,y]: vp){

        cout << "first: " << x << "second: " << y << '\n';
    }
}
//lowercase converter
string lowerconverter(string st) {

    for(char &ch: st){
        if(ch>= 'A' && ch <= 'Z'){
            ch += 'a';
            ch-= 'A';
        }
    }

    return st;
    
}


//Struct post
struct Post {
    long long ts; //acts as the comparison key for the avl tree
    string content; //whatever the user posts
    Post(long long t = 0, const string &c = "") {
    ts = t;
    content = c;
}

};

//Node
class Node {
public:
    Post post;
    Node *left, *right;
    int height; //not the usual height, height of an avl tree with only 1 node is defined to be 1 for convinience/personal preference , this is equivalent to the definition of height used in class.

    Node(const Post &p) {
    post = p;
    left = nullptr;
    right = nullptr;
    height = 1;
}

};

//AVL tree
class AVLTree {
private:
    Node *root;
    //utility
    int get_height(Node *n) {
         return n ? n->height : 0; 
    }

    int balance_factor(Node *n) {
         return n ? get_height(n->left) - get_height(n->right) : 0; 
    }

    void update_height(Node *n) {
        if (n) n->height = 1 + max(get_height(n->left), get_height(n->right));
    }

    Node* minvalnode(Node* node) {
        Node* cur = node;
        while (cur->left != nullptr){
            cur = cur->left;
        }
            


        return cur;
    }


    bool check(Node* r){

        if(!r){
            return true;
        }

        else return true;

    }


    //rotators
    Node* rightrot(Node* y) {
        Node* x = y->left;
        Node* T = x->right;

        x->right = y;
        y->left = T;

        update_height(y);
        update_height(x);

        return x;
    }

    Node* leftrot(Node* x) {
        Node* y = x->right;
        Node* T = y->left;

        y->left = x;
        x->right = T;
        update_height(x);
        update_height(y);

        return y;
    }


    

    //----helper insert func----
    Node* inserthelper(Node* node, const Post& p) {
        if (node == nullptr){ //base case
            return new Node(p);
        }
            

        if (p.ts < node->post.ts){ //recursively adding to the left
            node->left = inserthelper(node->left, p);
        }
            
        else{ //recursively adding to the right
            node->right = inserthelper(node->right, p);
        }
            
        //updating the height and finding the bf
        update_height(node); 
        int balance = balance_factor(node);

        //fixing imbalances by rotations

        //ll
        if (balance > 1 && p.ts < node->left->post.ts)
            return rightrot(node);

        //rr
        if (balance < -1 && p.ts > node->right->post.ts)
            return leftrot(node);

        //lr
        if (balance > 1 && p.ts > node->left->post.ts) {
            node->left = leftrot(node->left);
            return rightrot(node);
        }

        //rl
        if (balance < -1 && p.ts < node->right->post.ts) {
            node->right = rightrot(node->right);
            return leftrot(node);
        }

        return node;
    }
    
    //helper function for get_recent
    void collect_recent(Node* node, vector<string>& out, long long& need) {
        //base cases if we either reach a leaf or if we have already found 'need' no. of posts
        if (node == nullptr || need == 0){
            return;
        }
        //reverse inorder traversal right->root->left to get posts in descending order of ts


        
        collect_recent(node->right, out, need);


        //if we have already found all the posts needed
        if (need == 0){
            return;
        }
            
        //adding the post content to a vector out and updating need
        out.push_back(node->post.content);
        need-= 1;

        //if need>0 then recursively collect posts from the left
        collect_recent(node->left, out, need);



    }
    
    void deletesubtree(Node* node) {
        if (node == nullptr){
            return;
        }
            

        deletesubtree(node->left); deletesubtree(node->right); delete node;
    }


public:
    AVLTree() {
        root = nullptr;
    }

    ~AVLTree() {
        deletesubtree(root);
    }

    void insert(const Post& p) {
        root = inserthelper(root, p);
    }

    vector<string> get_recent(int N) {
        vector<string> out;

        //if N = -1,then we want all the posts made till date
        long long need = (N == -1) ? LLONG_MAX : N;

        collect_recent(root, out, need);
        return out;
    }

    bool is_empty() {
         return root == nullptr; 
        }

    //funcs used for debugging
    void print_inorder(Node* node) {

        if (node == nullptr) {
            return;
        }
        print_inorder(node->left);
        
        cout << node->post.ts << ": " << node->post.content << "\n";

        print_inorder(node->right);
    }







};

//struct for user which is like a node of the friendship graph
struct User {
    string name;
    //something like the adjacency list, vector<string> used for simplicity, if SUGGEST_FRIENDS or LIST_FRIENDS is used often then we should use a avl-like structure for the adj. list
    vector<string> friends;
    //avltree for posts. Note: according to me a linked list based data structure would be better for this task if we never/rarely need to delete posts
    AVLTree posts;
    

    User(const string &n){
        name = n;
    }
};

// -------------------- SocialNet --------------------
class SocialNet {
private:
    //hash map which stores string-user pairs for fast lookup
    unordered_map<string, User*> users;

    long long time = 1;

    bool is_friend(User* u, const string &f) {//checks if the user u has a friend named 'f'

        return find(u->friends.begin(), u->friends.end(), f) != u->friends.end();
    }

public:
    ~SocialNet() {
        for (auto &u : users) {
            delete u.second;
        }
    }

    bool add_user(const string &username) { //adds user with the name 'username' and returns true of they dont exist and returns false if user already exists
        string u = lowerconverter(username);

        int x = 0;

        if (users.count(u)) {
            cout << "ERROR: This user already exists, pls add a valid user\n";
            x++;
            return false;
        }
        //add pointer to the user to the hashmap and return true
        users[u] = new User(u);
        return true;
    }

    bool add_friend(const string &a, const string &b) {
        string u = lowerconverter(a), v = lowerconverter(b);


        if (!users.count(u) || !users.count(v)) {  // if either user do not exist

            int x = 0;
            
            if (!users.count(u) && !users.count(v)) {
                
                x++;
                cout << "ERROR: Both users '" << u << "' and '" << v << "' do not exist.\n";
                
            } 
            
            else if (!users.count(u)) {
                x+=2;
                cout << "ERROR: User '" << u << "' does not exist.\n";
                
            } 
            
            else {
                x+=3;
                cout << "ERROR: User '" << v << "' does not exist.\n";
                
            }
            
            return false;
        }

        if (u == v) {
            cout << "ERROR: you cant befriend yourself\n";
            return false;
        }


        auto &friends_u = users[u]->friends;
        auto &friends_v = users[v]->friends;

        if (is_friend(users[u], v)) {//we only need to check if v is in users friend list because u will also be in v's friend list
            cout << "ERROR: Friendship already exists.\n";
            return false;
        }

        //updating the friendlists of u and v
        friends_u.push_back(v);
        friends_v.push_back(u);
        return true;
    }

    vector<string> list_friends(const string &username) {

        string u = lowerconverter(username);
        if (!users.count(u)) {
            cout << "ERROR: User does not exist.\n";
            return {};
        }
        auto out = users[u]->friends;
        sort(out.begin(), out.end());
        return out;
    }

    vector<string> suggest_friends(const string &username, int N) {
        
        string u = lowerconverter(username);

        
        if (!users.count(u) || N == 0) {

            if(!users.count(u)){
                cout << "ERROR: User '" << u << "' does not exist.\n";
            }
            
            return {};
        }



        

        User* U = users[u];

        //map to store mutual friends
        unordered_map<string, int> mutual;

        // iterate over users friends
        for (auto &f : U->friends) {

            //iterate over friends friends
            for (auto &ff : users[f]->friends) {
                

                //if the friends friend is the user or the users friend then we dont increment mutual
                if (ff == u || is_friend(U, ff)) continue;

                //counts how many mutual friends between user and ff
                mutual[ff]+= 1;
            }
        }


        

        vector<pair<int, string>> candidates;
        for (auto &kv : mutual) {
            candidates.push_back({kv.second, kv.first});
        }

        
        sort(candidates.begin(), candidates.end(), [](auto &a, auto &b) {
            if (a.first != b.first){
                //sort first wrt to no. of mutual friends
                return a.first > b.first;
            }
            //sort according to alphabetical order
            return a.second < b.second;
        });

        
        vector<string> result;
        int tot = (int)candidates.size();
        int limit = min(tot, N);


        //top suggestions
        for (int i = 0; i < limit; i++) {
            result.push_back(candidates[i].second);
        }

        
        return result;
    }


    bool helpervalidator(const string& u, const string& v) {
        if (!users.count(u) || !users.count(v)) {
            if (!users.count(u) && !users.count(v)) {
                cout << "ERROR: Both users '" << u << "' and '" << v << "' do not exist.\n";
            } 
            
            
            else if (!users.count(u)) {
                cout << "ERROR: User '" << u << "' does not exist.\n";
            } 
            
            else {

                cout << "ERROR: User '" << v << "' does not exist.\n";
            }

            return false;
        }

        else{
            return true;
        }
        }
        


    int bfs(const string& start, const string& end) {
        
        unordered_map<string, bool> visited; visited[start] = true;
        queue<pair<string, int>> q; q.push({start, 0});

        
        

        while (!q.empty()) {
            auto [cur, d] = q.front(); 
            q.pop();
            
            for (auto &f : users[cur]->friends) {
                if (f == end) {
                    return d + 1;
                }


                if (!visited[f]) {
                    visited[f] = true;
                    q.push({f, d + 1});


                }
            }
        }
        
        return -1;
    }


    int degrees_of_separation(const string &a, const string &b) {
        string u = lowerconverter(a), v = lowerconverter(b);
        
        if (!helpervalidator(u, v)) {
            return -1;
        }

        if (u == v) {
            return 0;
        }

        return bfs(u, v);
    }


    bool add_post(const string &username, const string &content) {
        string u = lowerconverter(username);
        if (!users.count(u)) {
            cout << "ERROR: user does not exist.\n";
            return false;
        }
        users[u]->posts.insert(Post(time, content));
        time++;
        return true;
    }

    vector<string> output_posts(const string &username, int N) {
        string u = lowerconverter(username);
        if (!users.count(u)) {
            cout << "ERROR: User does not exist.\n";
            return {};
        }
        return users[u]->posts.get_recent(N);
    }


    bool delete_post(const string &username, const string &content){

        string u = lowerconverter(username);

        if(!users.count(u)){
            cout << "ERROR: user does not exist" << '\n';
            return false;
        }

        
    }
};

//string trimmers and helpers
bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}
void trimleftspaces(std::string &str){
    int i = 0;
    while (i < str.length() && is_space(str[i])) {
        i++;
    }
    str = str.substr(i);

}
void trimrightspaces(std::string &str){

    int i = str.length() - 1;
    while (i >= 0 && is_space(str[i])) {
        i--;
    }
    str = str.substr(0, i + 1);

}
void trimstring(std::string &str){
    trimleftspaces(str);
    trimrightspaces(str);
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(&cout);

    SocialNet sn;
    string line;


    while (getline(cin, line)) {
        trimstring(line);
        if (line.empty()) continue;

        string cmd;
        stringstream ss(line);
        ss >> cmd;

        
        if (cmd == "ADD_USER") {
            string u, extra;
            ss >> u;

            if (u.empty()) {
                cout << "ERROR: Invalid syntax. Usage: ADD_USER <username>" << '\n';
                continue;
            }

            ss >> extra;
            if (!extra.empty()) {
                cout << "ERROR: Invalid syntax. Usage: ADD_USER <username>" << '\n';
            continue;
            }
    
            if (sn.add_user(u)) {
                cout << "user " << u << " has been added." << '\n';
            }

        }

        
        else if (cmd == "ADD_FRIEND") {
            string a, b, extra;
            ss >> a >> b;
            
            if (a.empty() || b.empty()) {
                cout << "ERROR: Invalid syntax. Usage: ADD_FRIEND <user1> <user2>" << '\n';
                continue;
            }

            
            ss>> extra;
            if (!extra.empty()) {
                cout << "ERROR: Invalid syntax. Usage: ADD_FRIEND <user1> <user2>" << '\n';
                continue;
            }
    
            if (sn.add_friend(a, b)) {
                cout << a << " and " << b << " are now friends!" << '\n';
            }

        }

       
        else if (cmd == "ADD_POST") {//considers everything inside the first and the last opening quotes as the intended posts and flags an error if there is something after the last quote
            string u, content, extra;
            ss >> u;
            
            if (u.empty()) {
                cout << "ERROR: Invalid syntax. Usage: ADD_POST <username> \"<content>\"" << '\n';
                continue;
            }
            
            getline(ss, content);
            trimstring(content);
            
            if (content.empty() || content[0] != '"') {
                cout << "ERROR: Invalid syntax. Usage: ADD_POST <username> \"<content>\"" << '\n';
                continue;
            }
            
            content = content.substr(1); 
            
            
            int closing = content.rfind('"');
            
            if (closing == string::npos) {
                cout << "ERROR: Invalid syntax. Usage: ADD_POST <username> \"<content>\"" << '\n';
                continue;
            }
            
            
            string content_real = content.substr(0, closing);
            
            extra = content.substr(closing + 1);
            trimstring(extra);
            
            if (!extra.empty()) {
                cout << "ERROR: Invalid syntax. Usage: ADD_POST <username> \"<content>\"" << '\n';
                continue;
            }
            
            if (sn.add_post(u, content_real)) {
                cout << u << " posted: " << content_real << '\n';
            }
        }
 
       
        else if (cmd == "LIST_FRIENDS") {
            string u, extra;
            ss >> u;

            if (u.empty()) {
                cout << "ERROR: Invalid syntax. Usage: LIST_FRIENDS <username>\n";
                continue;
            }

            
            ss >> extra;
            if (!extra.empty()) {
                cout << "ERROR: Invalid syntax. Usage: LIST_FRIENDS <username>\n";
                continue;
            }

            auto f = sn.list_friends(u);

            if (!f.empty()) {
                cout << u << " has the following friends:" << '\n';

                for (auto &ff : f) {
                    cout << ff << "\n";
                }
            }

        }

        
        else if (cmd == "SUGGEST_FRIENDS") {
            string u;
            int N;
            if (!(ss >> u >> N)) { 
                    cout << "ERROR: Invalid syntax. Usage: SUGGEST_FRIENDS <username> <N>\n";
                    continue;
                }
                string extra;
                ss >> extra;
                if (!extra.empty()) { 
                    cout << "ERROR: Invalid syntax. Usage: SUGGEST_FRIENDS <username> <N>\n";
                    continue;
                }

            auto s = sn.suggest_friends(u, N);

            if(!s.empty()){

                cout << "The top " << s.size() << " suggested friends are: " << '\n'; 
            }
            
            for (auto &x : s) {
                cout << x << "\n";
            }
        }


       
        else if (cmd == "DEGREES_OF_SEPARATION") {
            string u1, u2, extra;
            ss >> u1 >> u2 >> extra;
            if (u1.empty() || u2.empty() || !extra.empty()) {
                cout << "ERROR: Invalid syntax. usage: DEGREES_OF_SEPARATION <user1> <user2>\n";
                continue;
            }
            cout << sn.degrees_of_separation(u1, u2) << "\n";
        }

        
        else if (cmd == "OUTPUT_POSTS") {
                string u;
                int N;

                
                if (!(ss >> u >> N)) {
                    cout << "ERROR: Invalid syntax. Usage: OUTPUT_POSTS <username> <N>\n";
                    continue;
                }

                
                string extra;
                if (ss >> extra) {
                    cout << "ERROR: Invalid syntax. usage: OUTPUT_POSTS <username> <N>\n";
                    continue;
                }

                
                auto p = sn.output_posts(u, N);
                for (auto &x : p) {
                    cout << x << '\n';
                }
        }

        else if (cmd == "END_SOCIALNET"){

            string extra;

            ss>>extra;

            if(!extra.empty()){
                cout << "ERROR: invalid syntax. usage: END_SOCIALNET\n";
                continue;
            }


            else{

                cout << "SocialNet is turning off!" << '\n';
                break;
            }
        }
        
        else {
            cout << "ERROR: Unknown command.\n";
        }
    }

    return 0;
}