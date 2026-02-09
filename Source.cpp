#include <iostream>
#include <random>
#include <chrono>
#include <climits>

class subvector {
private:
    int* mas;
    unsigned int top;
    unsigned int capacity;
public:
    subvector(); 
    ~subvector();
    bool push_back(int d);
    int pop_back(); 
    bool resize(unsigned int new_capacity);
    void shrink_to_fit();
    void clear();
    int getMasInd(unsigned int ind);
    int getCapacity();
    int getTop();
};
subvector::subvector() {
    this->mas = NULL;
    this->top = 0;
    this->capacity = 0;
}
bool subvector::resize(unsigned int new_capacity) {
    int* mas = new int[new_capacity];
    if (this->top > new_capacity) {
        for (unsigned int i = 0; i < new_capacity; i++) {
            mas[i] = this->mas[i];
        }
        this->top = new_capacity;
    }
    else {
        for (unsigned int i = 0; i < this->top; i++) {
            mas[i] = this->mas[i];
        }
    }
    this->capacity = new_capacity;
    delete[] this->mas;
    this->mas = mas;
    return 0;
}
bool subvector::push_back(int d) {
    if (this->top >= this->capacity - 1 || this->capacity == 0) {
        resize(this->capacity + 100);
    }
    this->mas[this->top++] = d;
    return 0;
}
int subvector::pop_back() {
    if (this->top == 0) return 0;
    this->top -= 1;
    return this->mas[this->top];
}
void subvector::shrink_to_fit() {
    int* mas = new int[this->top];
    for (unsigned int i = 0; i < this->top; i++) {
        mas[i] = this->mas[i];
    }
    this->capacity = this->top;
    delete[] this->mas;
    this->mas = mas;
}
void subvector::clear() {
    this->top = 0;
}
subvector::~subvector() {
    delete[] this->mas;
}
int subvector::getMasInd(unsigned int ind) {
    return mas[ind];
}
int subvector::getCapacity() {
    return capacity;
}
int subvector::getTop() {
    return top;
}



class subforwardlist {
private:
    bool last;
    int data;
    subforwardlist* next;
public:
    subforwardlist();
    ~subforwardlist();
    bool push_back(int d);
    int pop_back();
    bool push_forward(int d);
    int pop_forward();
    bool push_where(unsigned int where, int d);
    int erase_where(unsigned int where);
    void clear();
    unsigned int size();
};
subforwardlist::subforwardlist() {
    last = true;
    next = NULL;
}
bool subforwardlist::push_back(int d) {
    if (last == true) {
        last = false;
        data = d;
        next = new subforwardlist;
        return 1;
    }
    subforwardlist* l = this;
    while (!l->last) {
        l = l->next;
    }
    l->last = false;
    l->data = d;
    l->next = new subforwardlist;
    return 1;
}
int subforwardlist::pop_back() {
    if (last == true) return 0;
    if (next->last == true) {
        int d = data;
        delete next;
        last = true;
        return d;
    }
    subforwardlist* l = this;
    while (l->next->next->last == false) {
        l = l->next;
    }
    int d = l->next->data;
    delete l->next->next;
    l->next->next = nullptr;
    l->next->last = true;
    return d;
}
bool subforwardlist::push_forward(int d) {
    subforwardlist* sfl = new subforwardlist;
    sfl->data = data;
    sfl->last = last;
    sfl->next = next;
    data = d;
    last = false;
    next = sfl;
    return 1;
}
int subforwardlist::pop_forward() {
    if (last) return 0;
    int d = data;
    data = next->data;
    last = next->last;
    subforwardlist* tmp = next->next;
    next->next = nullptr;
    delete next;
    next = tmp;
    return d;
}
bool subforwardlist::push_where(unsigned int where, int d) {
    if (where == 0) {
        push_forward(d);
        return true;
    }
    subforwardlist* l = this;
    for (unsigned int i = 0; i < where - 1; ++i) {
        if (l->last) return 0;
        l = l->next;
    }
    if (l->last) return 0;
    subforwardlist* sfl = new subforwardlist;
    sfl->data = l->data;
    sfl->last = l->last;
    sfl->next = l->next;
    l->data = d;
    l->last = false;
    l->next = sfl;
    return 1;
}
int subforwardlist::erase_where(unsigned int where) {
    if (last) return 0;
    if (where == 0) {
        return pop_forward();
    }
    subforwardlist* l = this;
    for (unsigned int i = 0; i < where - 1; ++i) {
        if (l->last) return 0;
        l = l->next;
    }
    if (l->last || l->next->last) return 0;
    int d = l->next->data;
    subforwardlist* tmp = l->next->next;
    l->next->next = nullptr;
    delete l->next;
    l->next = tmp;
    return d;
}
unsigned int subforwardlist::size() {
    unsigned int c = 0;
    subforwardlist* l = this;
    while (!l->last) {
        c++;
        l = l->next;
    }
    return c;
}
void subforwardlist::clear() {
    if (!last && next != nullptr) {
        subforwardlist* l = next;
        while (l != nullptr) {
            subforwardlist* tmp = l->next;
            l->next = nullptr;
            delete l;
            l = tmp;
        }
        next = nullptr;
        last = true;
    }
}
subforwardlist::~subforwardlist() {
    clear();
}


class subset_node
{
private:
    int key;
    bool last;
    subset_node* left;
    subset_node* right;
    unsigned int vol;
public:
    subset_node();
    ~subset_node();
    bool insert(int k);
    bool remove(int k);
    subset_node* find(int k);
    unsigned int size();
    unsigned int height();
    void destructor();
    int* DFS();
};
subset_node::subset_node() {
    last = true;
    vol = 0;
    key = -1;
    left = NULL;
    right = NULL;
}
subset_node::~subset_node() {
    destructor();
}
bool subset_node::insert(int k) {
    if (last) {
        last = false;
        key = k;
        left = new subset_node();
        right = new subset_node();
        vol = 1;
        return true;
    }

    subset_node* current = this;
    subset_node* parent = NULL;

    if (k == key) {
        return false;
    }

    parent = current;

    if (k > current->key) {
        current = current->right;
    }
    else {
        current = current->left;
    }

    while (!current->last) {
        if (k == current->key) {
            return false;
        }

        parent = current;

        if (k > current->key) {
            current = current->right;
        }
        else {
            current = current->left;
        }
    }
    current->last = false;
    current->key = k;
    current->left = new subset_node();
    current->right = new subset_node();
    current->vol = 1;

    current = this;
    while (!current->last) { 
        current->vol++;
        if (k > current->key) {
            current = current->right;
        }
        else if (k < current->key) {
            current = current->left;
        }
        else {
            break;
        }
    }

    return true;
}
bool subset_node::remove(int k) {
    if (last) {
        return false;
    }

    subset_node* current = this;
    subset_node* parent = NULL;
    while (!current->last && current->key != k) {
        parent = current;
        if (k > current->key) {
            current = current->right;
        }
        else {
            current = current->left;
        }
    }
    if (current->last) {
        return false;
    }

    if (current->left->last && current->right->last) {
        delete current->left;
        delete current->right;
        current->left = NULL;
        current->right = NULL;
        current->last = true;
        current->vol = 0;
    }
    else if (current->right->last) {
        subset_node* left_child = current->left;
        current->key = left_child->key;
        current->vol = left_child->vol;
        current->last = left_child->last;
        subset_node* temp_left = left_child->left;
        subset_node* temp_right = left_child->right;
        delete current->right;
        current->left = temp_left;
        current->right = temp_right;
        left_child->left = NULL;
        left_child->right = NULL;
        delete left_child;
    }
    else if (current->left->last) {
        subset_node* right_child = current->right;
        current->key = right_child->key;
        current->vol = right_child->vol;
        current->last = right_child->last;
        subset_node* temp_left = right_child->left;
        subset_node* temp_right = right_child->right;
        delete current->left;

        current->left = temp_left;
        current->right = temp_right;

        right_child->left = NULL;
        right_child->right = NULL;
        delete right_child;
    }
    else {
        subset_node* min_parent = current;
        subset_node* min_node = current->right;
        while (!min_node->left->last) {
            min_parent = min_node;
            min_node = min_node->left;
        }
        int min_key = min_node->key;
        current->key = min_key;
        if (min_parent == current) {
            if (min_node->right->last) {
                delete min_node->left;
                delete min_node->right;
                min_node->left = NULL;
                min_node->right = NULL;
                min_node->last = true;
                min_node->vol = 0;
            }
            else {
                subset_node* right_child = min_node->right;
                delete min_node->left;
                min_node->key = right_child->key;
                min_node->vol = right_child->vol;
                min_node->last = right_child->last;
                min_node->left = right_child->left;
                min_node->right = right_child->right;
                right_child->left = NULL;
                right_child->right = NULL;
                delete right_child;
            }
        }
        else {
            if (min_node->right->last) {
                delete min_node->left;
                delete min_node->right;
                min_node->left = NULL;
                min_node->right = NULL;
                min_node->last = true;
                min_node->vol = 0;
            }
            else {
                subset_node* right_child = min_node->right;
                delete min_node->left;
                min_node->key = right_child->key;
                min_node->vol = right_child->vol;
                min_node->last = right_child->last;
                min_node->left = right_child->left;
                min_node->right = right_child->right;
                right_child->left = NULL;
                right_child->right = NULL;
                delete right_child;
            }
        }
    }
    current = this;
    while (!current->last) {
        current->vol--;
        if (k > current->key) {
            current = current->right;
        }
        else if (k < current->key) {
            current = current->left;
        }
        else {
            break;
        }
    }
    return true;
}
subset_node* subset_node::find(int k) {
    if (last) {
        return NULL;
    }
    subset_node* tr = this;
    while (true) {
        if (k == tr->key) {
            return tr;
        }
        if (k > tr->key) {
            if (tr->right->last) return NULL;
            else tr = tr->right;
        }
        else {
            if (tr->left->last) return NULL;
            else tr = tr->left;
        }
    }
}
unsigned int subset_node::size() {
    return vol;
}
unsigned int subset_node::height() {
    if (last) {
        return 0;
    }

    subset_node* arr[10000];
    subset_node* arr0[10000];
    int n = 1;
    int n0 = 0;

    arr[0] = this;
    unsigned int h = 1;

    while (n > 0) {
        n0 = 0;
        for (int i = 0; i < n; i++) {
            subset_node* tr = arr[i];
            if (!tr->left->last) {
                arr0[n0++] = tr->left;
            }
            if (!tr->right->last) {
                arr0[n0++] = tr->right;
            }
        }
        if (n0 > 0) {
            h++;
        }
        n = n0;
        for (int i = 0; i < n; i++) {
            arr[i] = arr0[i];
        }
    }
    return h;
}
void subset_node::destructor() {
    if (last) return;
    subset_node* stack[10000];
    int top = 0;
    stack[top++] = this;
    while (top > 0) {
        subset_node* current = stack[--top];
        if (current == NULL || current->last) {
            continue;
        }
        if (current->left != NULL && !current->left->last) {
            stack[top++] = current->left;
        }
        else if (current->left != NULL) {
            delete current->left;
            current->left = NULL;
        }
        if (current->right != NULL && !current->right->last) {
            stack[top++] = current->right;
        }
        else if (current->right != NULL) {
            delete current->right;
            current->right = NULL;
        }
        current->last = true;
    }
}
int* subset_node::DFS() {
    if (last) {
        return new int[0];
    }
    int* result = new int[vol];
    subset_node* stack[10000];
    int top = -1;
    subset_node* current = this;
    int index = 0;
    while (true) {
        while (current != NULL && !current->last) {
            stack[++top] = current;
            current = current->left;
        }
        if (top < 0) {
            break;
        }
        current = stack[top--];
        result[index++] = current->key;
        current = current->right;
    }
    return result;
}

using std::cout;
using std::endl;
using std::cin;
double get_time()
{
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() / 1e6;
}
int rand_uns(int min, int max)
{
    unsigned seed = std::chrono::steady_clock::now().time_since_epoch().count();
    static std::default_random_engine e(seed);
    std::uniform_int_distribution<int> d(min, max);
    return d(e);
}
int main()
{
    cout << "Choose your class\n0 - subvector\n1 - subforwardlist\n2 - subset \n";
    int mode;
    cin >> mode;
    while (mode < 0 || mode > 2) {
        cout << "Choose your class\n0 - subvector\n1 - subforwardlist\n2 - subset \n";
        cin >> mode;
    }
    if (mode == 0) {
        cout << "subvector\n";
        int n = 100000;
        int* test_sequence = new int[n], sum_for_O3 = 0, sum_check = 0,
            * pop_push_sequence_eq = new int[n],
            * pop_push_sequence_push = new int[n],
            * pop_push_sequence_pushpush = new int[n];
        double start = 0, finish = 0, total = 0;
        cout << std::fixed;
        cout.precision(4);
        //----------- Initialization
        start = get_time();
        for (int i = 0; i < n; i++)
        {
            test_sequence[i] = rand_uns(0, n - 1);
            pop_push_sequence_eq[i] = rand_uns(0, 1);
            pop_push_sequence_push[i] = rand_uns(0, 5);
            pop_push_sequence_pushpush[i] = rand_uns(0, 10);
        }
        finish = get_time();
        cout << "Test sequence initialization: \t\t" << finish - start << endl;
        subvector sv;
        //----------- Test 000 Straight push_back
        start = get_time();
        for (int i = 0; i < n; i++)
        {
            sv.push_back(test_sequence[i]);
        }
        finish = get_time();
        for (int i = 0; i < n; i++)   //!!! This is a hack to bamboozle the O3 optimization.
            sum_for_O3 += sv.getMasInd(i);  // I might as well use it to test push/pop.
        cout << "000 Straight push_back: \t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 001 Straight pop_back
        start = get_time();
        for (int i = 0; i < n; i++)
        {
            sum_check += sv.pop_back();
        }
        finish = get_time();
        if (sum_check != sum_for_O3)
        {
            cout << endl << "--- !!! Failed push/pop consistency !!! ---" << endl;
            return 0;
        }
        cout << "001 Straight pop_back: \t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 002 Straight resize up
        start = get_time();
        for (int i = 0; i < n; i++)
        {
            sv.resize(i);
        }
        finish = get_time();
        sv.shrink_to_fit();
        if (sv.getCapacity())
        {
            cout << endl << "--- !!! Failed resize/shrink consistency !!! ---" << endl;
            return 0;
        }
        cout << "002 Straight resize up: \t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 003 Random pop/push equal amount
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (int i = 0; i < n; i++)
        {
            if (pop_push_sequence_eq[i])
                sv.push_back(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_back();
        }
        finish = get_time();
        sv.clear();
        sv.shrink_to_fit();
        if (sv.getTop())
        {
            cout << endl << "--- !!! Falied clear !!! ---" << endl;
            return 0;
        }
        if (sv.getCapacity())
        {
            cout << endl << "--- !!! Falied shrink_to_fit !!! ---" << endl;
            return 0;
        }
        cout << "003 Random pop/push equal amount: \t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 004 Random pop/push more push
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (int i = 0; i < n; i++)
        {
            if (pop_push_sequence_push[i])
                sv.push_back(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_back();
        }
        finish = get_time();
        sv.clear();
        sv.shrink_to_fit();
        cout << "004 Random pop/push more push: \t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 005 Random pop/push much more push
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (int i = 0; i < n; i++)
        {
            if (pop_push_sequence_pushpush[i])
                sv.push_back(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_back();
        }
        finish = get_time();
        cout << "005 Random pop/push much more push: \t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- End of tests
        cout << "-----------" << endl << "Alltests finished, total time: \t" << total << endl;
        delete[] test_sequence;
        delete[] pop_push_sequence_eq;
        delete[] pop_push_sequence_push;
        delete[] pop_push_sequence_pushpush;
    }
    else if(mode == 1) {
        cout << "subforwardlist\n";
        unsigned int n = 10000;
        int* test_sequence = new int[n], sum_for_O3 = 0, test_sequence_sum = 0, ongoing_sum = 0,
            * push_sequence = new int[n],
            * pop_sequence = new int[n],
            * pop_push_sequence_eq = new int[n],
            * pop_push_sequence_push = new int[n],
            * pop_push_sequence_pushpush = new int[n],
            * four_ways_test = new int[n];
        double start = 0, finish = 0, total = 0;
        cout << std::fixed;
        cout.precision(4);
        //----------- Initialization
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            test_sequence[i] = rand_uns(0, n - 1);
            test_sequence_sum += test_sequence[i];
            push_sequence[i] = rand_uns(0, n - 1);
            pop_sequence[i] = rand_uns(0, n - 1);
            pop_push_sequence_eq[i] = rand_uns(0, 1);
            pop_push_sequence_push[i] = rand_uns(0, 5);
            pop_push_sequence_pushpush[i] = rand_uns(0, 10);
            four_ways_test[i] = rand_uns(0, 3);
        }

        finish = get_time();
        cout << "Test sequence initialization: \t\t\t\t" << finish - start << endl;
        subforwardlist sv;
        //----------- Test 000 Straight push_back
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sv.push_back(test_sequence[i]);
        }
        finish = get_time();
        cout << "000 Straight push_back: \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 001 Straight pop_forward
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (sv.pop_forward() != test_sequence[i])
            {
                cout << endl << "--- !!! Failed push/pop consistency !!! ---" << endl;
                return 0;
            }
        }
        finish = get_time();
        if (sv.size())
        {
            cout << endl << "--- !!! Failed push/pop consistency, some elememts stuck !!! ---" << endl;
            return 0;
        }
        cout << "001 Straight pop_forward: \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 002 Straight push_forward
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sv.push_forward(test_sequence[i]);
        }
        finish = get_time();
        cout << "002 Straight push_forward: \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 003 Straight pop_back
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (sv.pop_back() != test_sequence[i])
            {
                cout << endl << "--- !!! Failed push/pop consistency !!! ---" << endl;
                return 0;
            }
        }
        finish = get_time();
        if (sv.size())
        {
            cout << endl << "--- !!! Failed push/pop consistency, some elememts stuck !!! ---" << endl;
            return 0;
        }
        cout << "003 Straight pop_back: \t\t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 004 Random push_where
        for (unsigned int i = 0; i < n; i++)
        {
            sv.push_back(test_sequence[i]);
        }
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sv.push_where(push_sequence[i], test_sequence[i]);
        }
        finish = get_time();
        if (sv.size() != 2 * n)
        {
            cout << endl << "--- !!! Failed push/pop consistency, wrong elements number !!! ---" << endl;
            return 0;
        }
        ongoing_sum = 0;
        for (unsigned int i = 0; i < 2 * n; i++)
        {
            ongoing_sum += sv.pop_back();
        }
        if (sv.size())
        {
            cout << endl << "--- !!! Failed push/pop consistency, some elememts stuck !!! ---" << endl;
            return 0;
        }
        if (ongoing_sum != 2 * test_sequence_sum)
        {
            cout << endl << "--- !!! Failed push/pop consistency, sum incoherent !!! ---" << endl;
            return 0;
        }
        cout << "004 Random push_where: \t\t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 005 Random erase_where
        for (unsigned int i = 0; i < 2 * n; i++)
        {
            sv.push_back(test_sequence[i % n]);
        }
        sum_for_O3 = 0;
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sum_for_O3 += sv.erase_where(pop_sequence[i]);
        }
        finish = get_time();
        if (sv.size() != n)
        {
            cout << endl << "--- !!! Failed push/pop consistency, wrong elements number !!! ---" << endl;
            return 0;
        }
        sv.clear();
        if (sv.size())
        {
            cout << endl << "--- !!! Clear works wrongly !!! ---" << endl;
            return 0;
        }
        cout << "005 Random erase_where: \t\t\t\t" << finish - start << " \t\t" << sum_for_O3 << endl;
        total += finish - start;

        //----------- Test 006 Random pop/push back equal amount
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (pop_push_sequence_eq[i])
                sv.push_back(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_back();
        }
        finish = get_time();
        sv.clear();
        cout << "006 Random pop/push back equal amount: \t\t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 007 Random pop/push back more push
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (pop_push_sequence_push[i])
                sv.push_back(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_back();
        }
        finish = get_time();
        sv.clear();
        cout << "007 Random pop/push back more push: \t\t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 008 Random pop/push back much more push
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (pop_push_sequence_pushpush[i])
                sv.push_back(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_back();
        }
        finish = get_time();
        sv.clear();
        cout << "008 Random pop/push back much more push: \t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 009 Random pop/push forward equal amount
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (pop_push_sequence_eq[i])
                sv.push_forward(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_forward();
        }
        finish = get_time();
        sv.clear();
        cout << "009 Random pop/push forward equal amount: \t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 010 Random pop/push forward more push
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (pop_push_sequence_push[i])
                sv.push_forward(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_forward();
        }
        finish = get_time();
        sv.clear();
        cout << "010 Random pop/push forward more push: \t\t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 011 Random pop/push forward much more push
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (pop_push_sequence_pushpush[i])
                sv.push_forward(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_forward();
        }
        finish = get_time();
        sv.clear();
        cout << "011 Random pop/push forward much more push: \t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- Test 012 Random pop/push four ways
        sum_for_O3 = 0; // This variable will be printed so O3 won't cut the whole thing.
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (four_ways_test[i] == 0)
                sv.push_back(test_sequence[i]);
            else if (four_ways_test[i] == 1)
                sum_for_O3 += sv.pop_back();
            else if (four_ways_test[i] == 2)
                sv.push_forward(test_sequence[i]);
            else
                sum_for_O3 += sv.pop_forward();
        }
        finish = get_time();
        sv.clear();
        cout << "012 Random pop/push four ways: \t\t\t\t" << finish - start << "\t\t" << sum_for_O3 << endl;
        total += finish - start;
        //----------- End of tests
        //
        cout << "-----------" << endl << "Alltests finished, total time: \t" << total << endl;
        delete[] test_sequence;
        delete[] pop_push_sequence_eq;
        delete[] pop_push_sequence_push;
        delete[] pop_push_sequence_pushpush;
        delete[] push_sequence,
            delete[] pop_sequence,
            delete[] four_ways_test;
    }
    else if (mode == 2) {
        cout << "subset\n";
        unsigned int n = 10000;
        int* sequent_sequence = new int[n],
            * rand_sequence_10 = new int[n],
            * rand_sequence_100 = new int[n],
            * rand_sequence_n = new int[n],
            * rand_sequence_unique = new int[n],
            * sorted_sequence_unique = new int[n];
        double start = 0, finish = 0, total = 0;
        cout << std::fixed;
        cout.precision(4);
        //----------- Initialization
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sequent_sequence[i] = i;
            rand_sequence_10[i] = rand_uns(0, 10);
            rand_sequence_100[i] = rand_uns(0, 100);
            rand_sequence_n[i] = rand_uns(0, n);
        }
        for (unsigned int i = 0; i < n; i++)
        {
            rand_sequence_unique[i] = rand_uns(0, INT_MAX);
            for (unsigned int j = 0; j < i; j++)
                if (rand_sequence_unique[i] == rand_sequence_unique[j])
                {
                    i--;
                    break;
                }
        }
        for (unsigned int i = 0; i < n; i++)
            sorted_sequence_unique[i] = rand_sequence_unique[i];
        for (unsigned int i = 0; i < n; i++)
            for (unsigned int j = 0; j < n - i - 1; j++)
                if (sorted_sequence_unique[j] > sorted_sequence_unique[j + 1])
                {
                    int tmp = sorted_sequence_unique[j];
                    sorted_sequence_unique[j] = sorted_sequence_unique[j + 1];
                    sorted_sequence_unique[j + 1] = tmp;
                }

        finish = get_time();
        cout << "Test sequence initialization: \t\t\t\t" << finish - start << endl;
        subset_node sn;
        
        //----------- Test 000 Insert of a sequent sequence
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.insert(sequent_sequence[i]);
        }
        finish = get_time();
        if (sn.size() != n)
        {
            cout << endl << "--- !!! Failed insert consistency or size measurement, wrong number of elements !!! ---" << endl;
            return 0;
        }
        if (sn.height() != n)
        {
            cout << endl << "--- !!! Failed insert consistency or height measurement, wrong height !!! ---" << endl;
            return 0;
        }
        cout << "000 Insert of a sequent sequence: \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 001 Finding of a sequent sequence
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (!sn.find(sequent_sequence[i]))
            {
                cout << endl << "--- !!! Failed insert consistency or find, an element was not found !!! ---" << endl;
                return 0;
            }
        }
        if (sn.find( n + 1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        if (sn.find(-1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        finish = get_time();
        cout << "001 Finding of a sequent sequence: \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 002 Remove of a sequent sequence
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.remove(sequent_sequence[i]);
        }
        finish = get_time();
        if (sn.size() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or size measurement, elements stuck !!! ---" << endl;
            return 0;
        }
        if (sn.height() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or height measurement, too high for an empty tree !!! ---" << endl;
            return 0;
        }
        cout << "002 Remove of a sequent sequence: \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 003 Insert of a random sequence (0 - 10)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.insert( rand_sequence_10[i]);
        }
        finish = get_time();
        auto content = sn.DFS();
        auto size_content = sn.size();
        for (unsigned int i = 0; i < size_content - 1; i++)
            if (content[i] >= content[i + 1])
            {
                cout << endl << "--- !!! Failed content order, the left is larger than the right !!! ---" << endl;
                return 0;
            }
        delete[] content;
        cout << "003 Insert of a random sequence (0 - 10): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 004 Finding of a random sequence (0 - 10)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (!sn.find(rand_sequence_10[i]))
            {
                cout << endl << "--- !!! Failed insert consistency or find, an element was not found !!! ---" << endl;
                return 0;
            }
        }
        if (sn.find( n + 1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        if (sn.find(-1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        finish = get_time();
        cout << "004 Finding of a random sequence (0 - 10): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 005 Remove of a random sequence (0 - 10)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.remove(rand_sequence_10[i]);
        }
        finish = get_time();
        if (sn.size() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or size measurement, elements stuck !!! ---" << endl;
            return 0;
        }
        if (sn.height() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or height measurement, too high for an empty tree !!! ---" << endl;
            return 0;
        }
        cout << "005 Remove of a random sequence (0 - 10): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 006 Insert of a random sequence (0 - 100)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.insert(rand_sequence_100[i]);
        }
        finish = get_time();
        content = sn.DFS();
        size_content = sn.size();
        for (unsigned int i = 0; i < size_content - 1; i++)
            if (content[i] >= content[i + 1])
            {
                cout << endl << "--- !!! Failed content order, the left is larger than the right !!! ---" << endl;
                return 0;
            }
        delete[] content;
        cout << "006 Insert of a random sequence (0 - 100): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 007 Finding of a random sequence (0 - 100)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (!sn.find(rand_sequence_100[i]))
            {
                cout << endl << "--- !!! Failed insert consistency or find, an element was not found !!! ---" << endl;
                return 0;
            }
        }
        if (sn.find(n + 1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        if (sn.find(-1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        finish = get_time();
        cout << "007 Finding of a random sequence (0 - 100): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 008 Remove of a random sequence (0 - 100)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.remove(rand_sequence_100[i]);
        }
        finish = get_time();
        if (sn.size() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or size measurement, elements stuck !!! ---" << endl;
            return 0;
        }
        if (sn.height() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or height measurement, too high for an empty tree !!! ---" << endl;
            return 0;
        }
        cout << "008 Remove of a random sequence (0 - 100): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 009 Insert of a random sequence (0 - n)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.insert(rand_sequence_n[i]);
        }
        finish = get_time();
        cout << "009 Insert of a random sequence (0 - n): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 010 Finding of a random sequence (0 - n)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (!sn.find(rand_sequence_n[i]))
            {
                cout << endl << "--- !!! Failed insert consistency or find, an element was not found !!! ---" << endl;
                return 0;
            }
        }
        if (sn.find(n + 1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        if (sn.find(-1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        finish = get_time();
        cout << "010 Finding of a random sequence (0 - n): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 011 Remove of a random sequence (0 - n)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.remove(rand_sequence_n[i]);
        }
        finish = get_time();
        if (sn.size() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or size measurement, elements stuck !!! ---" << endl;
            return 0;
        }
        if (sn.height() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or height measurement, too high for an empty tree !!! ---" << endl;
            return 0;
        }
        cout << "011 Remove of a random sequence (0 - n): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 012 Insert of an unique sequence (0 - n)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.insert(rand_sequence_unique[i]);
        }
        finish = get_time();
        cout << "012 Insert of an unique sequence (0 - n): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 013 Finding of an unique sequence (0 - n)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            if (!sn.find( rand_sequence_unique[i]))
            {
                cout << endl << "--- !!! Failed insert consistency or find, an element was not found !!! ---" << endl;
                return 0;
            }
        }
        if (sn.find(n + 1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        if (sn.find(-1))
        {
            cout << endl << "--- !!! Failed find, an extra element was found !!! ---" << endl;
            return 0;
        }
        finish = get_time();
        cout << "013 Finding of an unique sequence (0 - n): \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 014 Checking the searchiness of the tree
        content = sn.DFS();
        size_content = sn.size();
        if (size_content != n)
        {
            cout << endl << "--- !!! Failed insert consistency or size measurement, wrong number of elements !!! ---" << endl;
            return 0;
        }
        for (unsigned int i = 0; i < size_content; i++)
        {
            if (content[i] != sorted_sequence_unique[i])
            {
                cout << endl << "--- !!! Failed order, DFS is supposed to sort the data !!! ---" << endl;
                return 0;
            }
        }
        delete[] content;
        cout << "014 Checking the searchiness of the tree: \t\t\t\t" << finish - start << endl;
        total += finish - start;
        //----------- Test 015 Remove of an unique sequence (0 - n)
        start = get_time();
        for (unsigned int i = 0; i < n; i++)
        {
            sn.remove(sorted_sequence_unique[i]);
        }
        finish = get_time();
        if (sn.size() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or size measurement, elements stuck !!! ---" << endl;
            return 0;
        }
        if (sn.height() != 0)
        {
            cout << endl << "--- !!! Failed insert consistency or height measurement, too high for an empty tree !!! ---" << endl;
            return 0;
        }
        cout << "015 Remove of a random sequence (0 - n): \t\t\t\t" << finish - start << endl;
        total += finish - start;

        //----------- End of tests
        //
        cout << "-----------" << endl << "Alltests finished, total time: \t" << total << endl;
        delete[] sequent_sequence;
        delete[] rand_sequence_10;
        delete[] rand_sequence_100;
        delete[] rand_sequence_n;
        delete[] rand_sequence_unique;
        delete[] sorted_sequence_unique;
    }
    
    return 0;
}