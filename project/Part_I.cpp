#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

// ====================== DATA STRUCTURES ======================
struct Node
{
    int id;                  // Spot/record identifier (index in input)
    vector<int> attributes;  // Attribute values (dimensions)
    Node *parent;            // Pointer to parent node in tree
    vector<Node *> children; // List of child nodes

    Node(int id_, const vector<int> &attrs = {}) : id(id_), attributes(attrs), parent(nullptr) {}
};

// ====================== GLOBAL VARIABLES ======================
int num_records, num_dims, num_timesteps, max_skyline;
string dataset_name;

vector<vector<int>> attributes;          // Attributes of all records [record][dim]
vector<int> entry_time, exit_time;       // Entry/exit timestep for each record
unordered_map<int, Node *> active_nodes; // Map from id to currently active Node*

// ====================== I/O FUNCTIONS ======================

// Reads setup info: num_records, num_dims, num_timesteps, max_skyline, dataset_name
void read_setup(const string &setup_path)
{
    ifstream fin(setup_path);
    fin >> num_records >> num_dims >> num_timesteps >> max_skyline >> dataset_name;
    fin.close();
}

// Reads attribute values for each record
void read_input(const string &input_path)
{
    ifstream fin(input_path);
    attributes.assign(num_records, vector<int>(num_dims));
    for (int i = 0; i < num_records; ++i)
        for (int j = 0; j < num_dims; ++j)
            fin >> attributes[i][j];
    fin.close();
}

// Reads entry and exit times for each record
void read_times(const string &times_path)
{
    ifstream fin(times_path);
    entry_time.resize(num_records);
    exit_time.resize(num_records);
    for (int i = 0; i < num_records; ++i)
        fin >> entry_time[i] >> exit_time[i];
    fin.close();
}

// ====================== SKYLINE TREE ALGORITHM ======================

// Returns true if a dominates b (minimize all dims)
bool dominates(const Node *a, const Node *b)
{
    bool less = false; // Will be true if at least one dim is strictly less
    for (size_t i = 0; i < a->attributes.size(); ++i)
    {
        if (a->attributes[i] > b->attributes[i])
            return false; // Not dominating
        if (a->attributes[i] < b->attributes[i])
            less = true; // Found a smaller value
    }
    return less;
}

// Inject node 'e' under 'parent' (recursive skyline insertion)
void inject(Node *parent, Node *e)
{
    // Copy parent's children to avoid iterator invalidation
    vector<Node *> children = parent->children;
    // Try to inject recursively if any child dominates 'e'
    for (Node *c : children)
    {
        if (dominates(c, e))
        {
            inject(c, e);
            return;
        }
    }
    // Add e as a direct child of parent
    parent->children.push_back(e);
    e->parent = parent;

    // Check if e dominates any children and move them under e
    for (Node *c : children)
    {
        if (dominates(e, c))
        {
            // Remove c from parent's children
            auto it = find(parent->children.begin(), parent->children.end(), c);
            if (it != parent->children.end())
                parent->children.erase(it);
            // Move c under e
            e->children.push_back(c);
            c->parent = e;
        }
    }
}

// Remove node e, and re-inject its children to keep skyline tree correct
void eject(Node *e, Node *root)
{
    Node *parent = e->parent;
    // Copy e's children (so we can re-inject them after removing e)
    vector<Node *> children = e->children;
    // Remove e from its parent
    if (parent)
    {
        auto it = find(parent->children.begin(), parent->children.end(), e);
        if (it != parent->children.end())
            parent->children.erase(it);
    }
    // Re-inject all children under the parent (or root)
    for (Node *c : children)
    {
        inject(parent ? parent : root, c);
    }
}

// Recursively free memory for all nodes in tree
void clear_tree(Node *node)
{
    for (Node *child : node->children)
        clear_tree(child);
    delete node;
}

// ====================== OUTPUT & CHECKER ======================

// Write skyline IDs to output file (one line per timestep, sorted IDs)
void write_skyline_line(ofstream &fout, const vector<int> &skyline_ids)
{
    for (size_t i = 0; i < skyline_ids.size(); ++i)
    {
        fout << skyline_ids[i];
        if (i + 1 != skyline_ids.size())
            fout << " ";
    }
    fout << endl;
}

// Compare two files line by line, report the first difference (returns true if all match)
bool check_output(const string &user_out, const string &ref_out)
{
    ifstream fuser(user_out), fref(ref_out);
    string user_line, ref_line;
    int line_no = 1;
    bool all_ok = true;
    while (getline(fuser, user_line) && getline(fref, ref_line))
    {
        if (user_line != ref_line)
        {
            cout << "Mismatch at line " << line_no << ":\n";
            cout << "  Your output:    [" << user_line << "]\n";
            cout << "  Expected (ref): [" << ref_line << "]\n";
            all_ok = false;
            break;
        }
        ++line_no;
    }
    // If file lengths differ
    if (all_ok)
    {
        if ((getline(fuser, user_line) && !fref.eof()) || (getline(fref, ref_line) && !fuser.eof()))
        {
            cout << "Mismatch: Output file length differs from reference.\n";
            all_ok = false;
        }
    }
    fuser.close();
    fref.close();
    if (all_ok)
        cout << "✅ Output matches reference! Well done.\n";
    return all_ok;
}

// ====================== MAIN FUNCTION ======================

int main()
{
    // --- File names (edit for other datasets if needed) ---
    string setup_file = "small.setup";
    string input_file = "small.input";
    string times_file = "small.times";
    string out_file = "small.out";
    string refout_file = "small.refout"; // For checker

    // --- 1. READ INPUT FILES ---
    read_setup(setup_file); // Read problem parameters and dataset name
    read_input(input_file); // Read spot/record attributes
    read_times(times_file); // Read entry and exit times for spots

    // --- 2. INIT ROOT AND OUTPUT FILE ---
    Node *root = new Node(-1); // Root node with dummy id
    ofstream fout(out_file);   // Output file for skyline answers

    // --- 3. MAIN TIMESTEP LOOP ---
    for (int t = 1; t <= num_timesteps; ++t)
    {
        // --- Inject new records entering at t ---
        for (int i = 0; i < num_records; ++i)
        {
            if (entry_time[i] == t)
            {
                Node *node = new Node(i, attributes[i]);
                active_nodes[i] = node;
                inject(root, node); // Insert node into skyline tree
            }
        }

        // --- Eject records leaving at t ---
        for (int i = 0; i < num_records; ++i)
        {
            if (exit_time[i] == t && active_nodes.count(i))
            {
                Node *node = active_nodes[i];
                eject(node, root); // Remove node from skyline tree
                active_nodes.erase(i);
                delete node; // Free memory
            }
        }

        // --- Output current skyline IDs for this timestep ---
        vector<int> skyline_ids;
        for (Node *c : root->children)
            skyline_ids.push_back(c->id);
        sort(skyline_ids.begin(), skyline_ids.end()); // To match .refout format

        write_skyline_line(fout, skyline_ids);
    }

    fout.close();

    // --- 4. FREE MEMORY ---
    clear_tree(root);

    // --- 5. AUTO-CHECK CORRECTNESS ---
    cout << "\nAuto-checking your output against reference..." << endl;
    check_output(out_file, refout_file);

    return 0;
}
