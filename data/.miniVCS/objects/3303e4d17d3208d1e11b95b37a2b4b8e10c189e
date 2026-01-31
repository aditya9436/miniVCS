#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <iomanip>

//abcdefghijk
using namespace std;

// Trim helpers
static inline string &ltrim(string &s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch){ return !isspace(ch); }));
    return s;
}
static inline string &rtrim(string &s) {
    s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch){ return !isspace(ch); }).base(), s.end());
    return s;
}
static inline string &trim(string &s) { return ltrim(rtrim(s)); }

vector<string> split_csv(const string &line) {
    vector<string> out;
    string cur;
    for (char c : line) {
        if (c == ',') {
            out.push_back(trim(cur));
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    out.push_back(trim(cur));
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== DEBUG MODE: Invoice Generator ===\n\n";

    // Try opening vehicles.csv
    ifstream vf("vehicles.csv");
    if (!vf.is_open()) {
        cerr << "ERROR: Could not open vehicles.csv\n";
        cerr << "Make sure vehicles.csv is in the SAME folder as this program\n";
        return 1;
    }

    cout << "[OK] vehicles.csv opened successfully.\nFirst few lines:\n";
    {
        string l;
        int count = 0;
        ifstream tmp("vehicles.csv");
        while (getline(tmp, l) && count < 5) {
            cout << "  " << l << "\n";
            count++;
        }
    }

    // Try opening trips.csv
    ifstream tf("trips.csv");
    if (!tf.is_open()) {
        cerr << "ERROR: Could not open trips.csv\n";
        cerr << "Make sure trips.csv is in the SAME folder as this program\n";
        return 1;
    }

    cout << "\n[OK] trips.csv opened successfully.\nFirst few lines:\n";
    {
        string l;
        int count = 0;
        ifstream tmp("trips.csv");
        while (getline(tmp, l) && count < 5) {
            cout << "  " << l << "\n";
            count++;
        }
    }

    // Read vehicles
    cout << "\nReading vehicles.csv...\n";
    unordered_map<string, double> vehicleVolume;
    string line;
    bool header = true;
    int vehicle_count = 0;

    // reset vf to beginning (we used a tmp to print first lines)
    vf.clear();
    vf.seekg(0);

    while (getline(vf, line)) {
        if (header) { header = false; continue; }
        if (line.empty()) continue;

        auto parts = split_csv(line);
        if (parts.size() < 2) continue;

        string v = parts[0];
        double vol = 0.0;
        try { vol = stod(parts[1]); } catch(...) { vol = 0.0; }

        trim(v);
        vehicleVolume[v] = vol;
        vehicle_count++;
    }

    cout << "Loaded vehicles: " << vehicle_count << "\n";

    // Read trips
    cout << "\nReading trips.csv...\n";
    vector<tuple<string,string,long long>> trips;
    header = true;
    int trip_count = 0;

    // reset tf to beginning
    tf.clear();
    tf.seekg(0);

    while (getline(tf, line)) {
        if (header) { header = false; continue; }
        if (line.empty()) continue;

        auto parts = split_csv(line);
        if (parts.size() < 3) continue;

        string date = parts[0];
        string v = parts[1];
        long long t = 0;
        try { t = stoll(parts[2]); } catch(...) { t = 0; }

        trim(date); trim(v);

        trips.emplace_back(date, v, t);
        trip_count++;
    }

    cout << "Loaded trips: " << trip_count << "\n";

    if (trip_count == 0) {
        cerr << "ERROR: trips.csv has no valid data rows.\n";
        return 1;
    }

    // Ask user values
    double rate, trans;
    cout << "\nEnter Rate per CUM: ";
    if (!(cin >> rate)) { cerr << "Invalid rate input\n"; return 1; }

    cout << "Enter Transport per Trip: ";
    if (!(cin >> trans)) { cerr << "Invalid transport input\n"; return 1; }

    // Print output to console (tab separated)
    cout << "\n=== GENERATED TABLE (console) ===\n";
    cout << "Date\tVehicle\tTrips\tVolume(CUM)\tMaterial\tTransport\tTotal\n";
    cout << fixed << setprecision(2);

    long double sMat = 0, sTrans = 0, sTot = 0;

    for (auto &rec : trips) {
        string d, v; long long t;
        tie(d, v, t) = rec;

        double vol = vehicleVolume.count(v) ? vehicleVolume[v] : 0.0;

        long double rowVol = vol * t;
        long double mat = rowVol * rate;
        long double tr = t * trans;
        long double tot = mat + tr;

        sMat += mat; sTrans += tr; sTot += tot;

        cout << d << "\t" << v << "\t" << t << "\t"
             << (double)rowVol << "\t" << (double)mat << "\t"
             << (double)tr << "\t" << (double)tot << "\n";
    }

    cout << "\nTOTAL MATERIAL:\t" << (double)sMat << "\n";
    cout << "TOTAL TRANSPORT:\t" << (double)sTrans << "\n";
    cout << "GRAND TOTAL:\t" << (double)sTot << "\n";

    // -------- Now generate HTML file (invoice.html) ----------
    const string outname = "invoice.html";
    ofstream html(outname);
    if (!html.is_open()) {
        cerr << "ERROR: Could not create " << outname << "\n";
        return 1;
    }

    html << "<!doctype html>\n<html>\n<head>\n<meta charset=\"utf-8\">\n";
    html << "<title>Invoice Table</title>\n";
    html << "<style>\n"
         << "body{font-family: Arial, Helvetica, sans-serif; padding:20px}\n"
         << "table{border-collapse: collapse; width:100%; max-width:1100px}\n"
         << "th,td{border:1px solid #333; padding:8px; text-align:left}\n"
         << "th{background:#f2f2f2}\n"
         << ".right{text-align:right}\n"
         << ".totals td{font-weight:bold}\n"
         << "</style>\n</head>\n<body>\n";

    html << "<h2>Invoice — Generated Table</h2>\n";
    html << "<table>\n";
    html << "<thead>\n<tr>\n"
         << "<th>Date</th>\n"
         << "<th>Vehicle No.</th>\n"
         << "<th>Trips</th>\n"
         << "<th>Volume (CUM)</th>\n         "
         << "<th>Material (Rs.)</th>\n"
         << "<th>Transport (Rs.)</th>\n"
         << "<th>Total (Rs.)</th>\n"
         << "</tr>\n</thead>\n<tbody>\n";

    // write rows to html
    for (auto &rec : trips) {
        string d, v; long long t;
        tie(d, v, t) = rec;

        double vol = vehicleVolume.count(v) ? vehicleVolume[v] : 0.0;
        long double rowVol = vol * t;
        long double mat = rowVol * rate;
        long double tr = t * trans;
        long double tot = mat + tr;

        html << "<tr>\n";
        html << "<td>" << d << "</td>\n";
        html << "<td>" << v << "</td>\n";
        html << "<td class=\"right\">" << t << "</td>\n";
        html << "<td class=\"right\">" << fixed << setprecision(2) << (double)rowVol << "</td>\n";
        html << "<td class=\"right\">" << fixed << setprecision(2) << (double)mat << "</td>\n";
        html << "<td class=\"right\">" << fixed << setprecision(2) << (double)tr << "</td>\n";
        html << "<td class=\"right\">" << fixed << setprecision(2) << (double)tot << "</td>\n";
        html << "</tr>\n";
    }

    // totals row
    html << "</tbody>\n<tfoot>\n<tr class=\"totals\">\n";
    html << "<td colspan=\"4\" style=\"text-align:right\">Totals</td>\n";
    html << "<td class=\"right\">" << fixed << setprecision(2) << (double)sMat << "</td>\n";
    html << "<td class=\"right\">" << fixed << setprecision(2) << (double)sTrans << "</td>\n";
    html << "<td class=\"right\">" << fixed << setprecision(2) << (double)sTot << "</td>\n";
    html << "</tr>\n</tfoot>\n</table>\n";

    html << "<p>Tip: open this file in a browser and copy the table into Word, or open this HTML directly in Word.</p>\n";
    html << "</body>\n</html>\n";
    html.close();

    cout << "\nGenerated '" << outname << "' in current folder. Open it in browser or Word.\n";

    return 0;
}
