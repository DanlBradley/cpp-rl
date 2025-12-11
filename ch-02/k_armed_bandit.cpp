#include <algorithm>
#include <iostream>
#include "../helpers/helpers.h"
#include <vector>
#include <string>

//Basic implementation of the k-armed bandit RL algorithm.

class BanditArm {
public:
    BanditArm(double reward) {
        reward_ = reward;
        pull_count_ = 0;
    }

    double Pull() {
        pull_count_++;
        return NormalDistribution(reward_, 1.0);
    }

    int GetPullCount() const { return pull_count_; }

private:
    double reward_;
    int pull_count_;
};


/**
 * @brief Incremental reward update (sample average method)
 *
 * Implements the incremental formula from Sutton & Barto (2.3):
 * \f[
 *   Q_{k+1} = Q_k + \frac{1}{n}[R_k - Q_k]
 * \f]
 *
 * @param Q_k Current estimate
 * @param R_k New reward sample
 * @param n Number of samples (must be > 0)
 * @return Updated estimate Q_{k+1}
 */
double StationaryReward(double est_reward, double reward, int pull_count) {
    return est_reward + (1.0/pull_count) * (reward - est_reward);
}

/**
 * @brief Incremental reward update (sample average method)
 *
 * Implements the incremental formula from Sutton & Barto (2.5):
 * \f[
 *   Q_{n+1} = Q_n + \alpha[R_n - Q_n]
 * \f]
 *
 * @param est_reward Current estimate
 * @param reward New reward sample
 * @param alpha Number of samples (must be > 0)
 * @return Updated estimate Q_{n+1}
 */
double NonStationaryReward(double est_reward, double reward, double alpha) {
    return est_reward + alpha * (reward - est_reward);
}


std::vector<double> Ch2Bandit(double epsilon, int num_steps) {
    //Step 1. Initialize values
    int k = 10;
    std::string file_name = "bandit_rewards_1.csv";
    std::vector<double> true_rewards = {0.2, -0.8, 1.8, 0.4, 1.5, -1.2, -0.2, -1.0, 1.0, -0.5};
    std::vector<double> estimated_rewards;
    std::vector<BanditArm> bandit_choices;

    for (int i = 0; i < k; i++) {
        bandit_choices.push_back(BanditArm(true_rewards[i]));
        estimated_rewards.push_back(0.0);
    }

    std::vector<double> logged_rewards;

    for (int i = 0; i < num_steps; i++) {
        //Step 2. Loop:
        //2a. First, randomly select A with the probabilities:
        double greedyChoice = RandomRange(0.0, 1.0);
        int A; //-1 flag

        if (greedyChoice > epsilon) {
            //2a1. A = argmax(Q(a)) with probability 1 - epsilon (pick random max value)
            double max_value = *std::ranges::max_element(estimated_rewards);
            std::vector<int> best_arms;
            for (int i = 0; i < k; i++) {
                if (estimated_rewards[i] == max_value) {
                    best_arms.push_back(i);
                }
            }
            A = best_arms[RandomRange(0, best_arms.size() - 1)];
        } else {
            //2a2. A = random action w/ probability epsilon
            A = RandomRange(0, k - 1); //randomly selects integer from 0 to k
        }


        //2b. R = bandit(A) <- the bandit function, basically just returns value for a given action
        double reward = bandit_choices[A].Pull();
        double est_temp =estimated_rewards[A];
        //Step 3. Update the estimated reward and print results
        estimated_rewards[A] = StationaryReward(
            estimated_rewards[A],
            reward,
            bandit_choices[A].GetPullCount());

        // printf("Greedy Choice taken: %f, Est. Reward: %f\n", greedyChoice, est_temp);
        // printf("Choice: %d, Actual Reward: %f\n", A, reward);
        // printf("Updated estimated reward: %f\n", estimated_rewards[A]);
        logged_rewards.push_back(reward);
    }

    // for (int i = 0; i < k; i++) {
    //     printf("Estimated reward for arm %d: %f, difference from actual: %f\n", i,
    //         estimated_rewards[i],
    //         estimated_rewards[i] - (true_rewards[i]));
    // }
    //output to code
    return logged_rewards;
}

void RunMultipleTrials() {
    int num_runs = 2000;
    int num_steps = 10000;
    std::vector<double> epsilons = {0.0, 0.01, 0.1};

    for (double epsilon : epsilons) {
        std::cout << "Running " << num_runs << " trials for epsilon=" << epsilon << std::endl;

        // Running sum for each step (accumulate as we go)
        std::vector<double> sum_rewards(num_steps, 0.0);

        for (int run = 0; run < num_runs; run++) {
            if (run % 100 == 0) {
                std::cout << "  Run " << run << "/" << num_runs << std::endl;
            }

            // Get this run's rewards
            std::vector<double> run_rewards = Ch2Bandit(epsilon, num_steps);

            // Add to running sum
            for (int step = 0; step < num_steps; step++) {
                sum_rewards[step] += run_rewards[step];
            }
            // run_rewards goes out of scope and is freed
        }

        // Divide by num_runs to get average
        for (int step = 0; step < num_steps; step++) {
            sum_rewards[step] /= num_runs;
        }

        // Save averaged results
        std::string filename = "bandit_rewards_eps_" + std::to_string(epsilon) + ".csv";
        SaveVectorToCSV(sum_rewards, filename, "reward");
        std::cout << "Saved " << filename << std::endl;
    }
}
