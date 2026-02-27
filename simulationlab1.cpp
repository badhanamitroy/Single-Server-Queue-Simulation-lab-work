#include <iostream> 
#include <string>
#include <vector> 
#include <iomanip>
#include <algorithm>
using namespace std;

int main() {
    cout << "Simulation LAB 1" << endl;

    int customerCount = 0;
    string enter;
    int RandAT = -1;
    int IAT = 0;
    int AT = 0;
    int RandST = -1;
    int ST = 0;
    int TSB = 0;
    int WT = 0;
    int TSE = 0;
    int TSS = 0;
    int ITS = 0;

    vector<int> CSL;
    vector<string> RAT;
    vector<int> IATs;
    vector<int> ATs;
    vector<int> RSTs;
    vector<int> STs;
    vector<int> TSBs;
    vector<int> WTs;
    vector<int> TSEs;
    vector<int> TSSs;
    vector<int> ITSs;

    while (true) {
        cout << "\nWant to Add new Customer?\n(Type Yes to enter new customer. Type No to stop entry): ";
        cin >> enter;
        cout << endl;

        if (enter == "Yes" || enter == "yes" || enter == "YES") {
            cout << "---------------------------------------------------"<<endl;
            customerCount++;
            cout << "Customer: " << customerCount << endl<<endl;

            // Random Arrival Time input
            string ratStr;
            if (customerCount > 1) {
                cout << "Enter Random Arrival Time (1 - 1000): ";
                cin >> RandAT;
                ratStr = to_string(RandAT);
            } else {
                RandAT = -1;
                ratStr = "-";
                cout << "Random Arrival Time: -" << endl;
            }

            // Inter Arrival Time mapping
            if (RandAT == -1) IAT = 0;
            else if (RandAT <= 125) IAT = 1;
            else if (RandAT <= 250) IAT = 2;
            else if (RandAT <= 375) IAT = 3;
            else if (RandAT <= 500) IAT = 4;
            else if (RandAT <= 625) IAT = 5;
            else if (RandAT <= 750) IAT = 6;
            else if (RandAT <= 875) IAT = 7;
            else if (RandAT <= 1000) IAT = 8;
            else {
                cout << "Invalid RandAT range! Please enter 1 to 1000." << endl;
                continue;
            }

            // Arrival Time = cumulative sum of IAT
            AT += IAT;

            cout << "Inter Arrival Time (IAT): " << IAT << endl;
            cout << "Arrival Time (AT): " << AT << endl;

            // Random Service Time input
            cout << "Enter Random Service Time (1 - 100): ";
            cin >> RandST;

            // Service time calculation
            if (RandST <= 0) ST = 0;
            else if (RandST <= 10) ST = 1;
            else if (RandST <= 30) ST = 2;
            else if (RandST <= 60) ST = 3;
            else if (RandST <= 85) ST = 4;
            else if (RandST <= 95) ST = 5;
            else if (RandST <= 100) ST = 6;
            else {
                cout << "Invalid RandST range! Please enter 1 to 100." << endl;
                continue;
            }
            cout << "Service Time (ST): " << ST << endl;

            // Time Service Beginning 
            if (customerCount == 1) TSB = AT;
            else TSB = max(AT, TSEs.back());

            // Waiting Time
            WT = TSB - AT;
            cout << "Waiting Time (WT): " << WT << endl;

            // Time Service Ending
            TSE = TSB + ST;
            cout << "Time Service Ending (TSE): " << TSE << endl;
            
            // Time Spent in System
            TSS = TSE - AT;
            cout << "Time Spent in System (TSS): " << TSS << endl;
            
            // Idle time of server
            if (customerCount == 1) ITS = AT;
            else ITS = max(0,AT-TSEs.back());
            cout << "Idle time of server (ITS): " << ITS << endl;

            cout << "---------------------------------------------------"<<endl;
            // Save row into table
            CSL.push_back(customerCount);
            RAT.push_back(ratStr);
            IATs.push_back(IAT);
            ATs.push_back(AT);
            RSTs.push_back(RandST);
            STs.push_back(ST);
            TSBs.push_back(TSB);
            WTs.push_back(WT);
            TSEs.push_back(TSE);
            TSSs.push_back(TSS);
            ITSs.push_back(ITS);
        }
        else if (enter == "No" || enter == "no" || enter == "NO") {
            cout << "\nCustomer input stopped. Thanks for using us." << endl;

            // Print Customer Table
            cout << "\nCustomer table:\n";
            cout << left
                 << setw(6)  << "CSL"
                 << setw(6)  << "RAT"
                 << setw(6)  << "IAT"
                 << setw(6)  << "AT"
                 << setw(6)  << "RST"
                 << setw(6)  << "ST"
                 << setw(6)  << "TSB"
                 << setw(6)  << "WT"
                 << setw(6)  << "TSE"
                 << setw(6)  << "TSS"
                 << setw(6)  << "ITS"
                 << "\n";

            cout << "___________________________________________________________________\n";

            for (int i = 0; i < (int)CSL.size(); i++) {
                cout << left
                     << setw(6) << CSL[i]
                     << setw(6) << RAT[i]
                     << setw(6) << IATs[i]
                     << setw(6) << ATs[i]
                     << setw(6) << RSTs[i]
                     << setw(6) << STs[i]
                     << setw(6) << TSBs[i]
                     << setw(6) << WTs[i]
                     << setw(6) << TSEs[i]
                     << setw(6) << TSSs[i]
                     << setw(6) << ITSs[i]
                     << "\n";
            }
            
           // ===================== Required Summary Only =====================
            cout << "\nServer Summary" << endl;
            cout << "---------------------------------------------------" << endl;
            
            int N = (int)CSL.size();
            
            // Totals
            int total_wait_time = 0;
            for (int w : WTs) total_wait_time += w;
            
            int customers_waited = 0;
            int total_wait_time_waiters = 0;
            for (int w : WTs) {
                if (w > 0) {
                    customers_waited++;
                    total_wait_time_waiters += w;
                }
            }
            
            int total_idle_time = 0;
            for (int it : ITSs) total_idle_time += it;
            
            int total_run_time = (TSEs.empty()) ? 0 : TSEs.back();
            
            int total_service_time = 0;
            for (int s : STs) total_service_time += s;
            
            int sum_iat = 0;
            for (int x : IATs) sum_iat += x;
            
            int total_time_in_system = 0;
            for (int t : TSSs) total_time_in_system += t;
            
            // Metrics (use double to avoid integer division)
            double avg_wait_all = (N > 0) ? (double)total_wait_time / N : 0.0;
            
            double prob_wait = (N > 0) ? (double)customers_waited / N : 0.0;
            double prob_wait_pct = prob_wait * 100.0;
            
            double prob_idle = (total_run_time > 0) ? (double)total_idle_time / total_run_time : 0.0;
            double prob_idle_pct = prob_idle * 100.0;
            
            double avg_service = (N > 0) ? (double)total_service_time / N : 0.0;
            
            // Average time between arrivals: sum_iat / (N-1)
            int denom_arrivals = max(0, N - 1);
            double avg_iat = (denom_arrivals > 0) ? (double)sum_iat / denom_arrivals : 0.0;
            
            double avg_wait_waiters = (customers_waited > 0) ? (double)total_wait_time_waiters / customers_waited : 0.0;
            
            double avg_time_in_system = (N > 0) ? (double)total_time_in_system / N : 0.0;
            
            // Print EXACTLY the requested items, in your shown style
            cout << fixed << setprecision(3);
            
            cout << "Average waiting time = (Total time customer wait in queue / Number of customers) = ("
                 << total_wait_time << "/" << N << ") = " << avg_wait_all << " min\n";
            
            cout << "Probability customer has to wait in queue = (Customers who wait / Number of customers) = ("
                 << customers_waited << "/" << N << ") = " << prob_wait
                 << " = " << setprecision(1) << prob_wait_pct << "%\n";
            
            cout << setprecision(3);
            cout << "Probability of idle time = (Total idle time / Total run time) = ("
                 << total_idle_time << "/" << total_run_time << ") = " << prob_idle
                 << " = " << setprecision(1) << prob_idle_pct << "%\n";
            
            cout << setprecision(3);
            cout << "Average service time = (Total service time / Number of customers) = ("
                 << total_service_time << "/" << N << ") = " << avg_service << "\n";
            
            cout << "Average time between arrival = (Sum of time between arrival / (Number of arrival - 1)) = ("
                 << sum_iat << "/" << denom_arrivals << ") = " << avg_iat << " mins\n";
            
            cout << "Average waiting time for those who wait = (Total wait time of waiters / Customers who wait) = ("
                 << total_wait_time_waiters << "/" << customers_waited << ") = " << avg_wait_waiters << "\n";
            
            cout << "Average time customer spent in system = (Total time spent in system / Total customers) = ("
                 << total_time_in_system << "/" << N << ") = " << avg_time_in_system << " mins\n";
            
            cout << "---------------------------------------------------" << endl;
            // ================================================================




            break;
        }
        else {
            cout << "Invalid input. Please type Yes or No." << endl;
        }
    }

    return 0;
}