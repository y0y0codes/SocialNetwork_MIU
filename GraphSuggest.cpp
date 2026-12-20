// ============================================================
// Social Network V3 - Person 3: BFS friend suggestions + ranking
// File: GraphSuggest.cpp - Graph::countMutual and Graph::suggestFriends (BFS + ranking).
// ============================================================

#include "Graph.h"
#include "ArrayQueue.h"

static_assert(MAX_USERS <= QUEUE_CAPACITY, "Queue must be able to hold every user");

int Graph::countMutual(int a, int b) const {
    int c = 0;
    for (int k = 0; k < userCount; k++)
        if (adj[a][k] && adj[k][b])
            c++;
    return c;
}

int Graph::suggestFriends(int userId, int outIdx[], int outMutual[], int maxOut) const {
    int start = findIndex(userId);
    if (start == -1)
        return -1;

    int dist[MAX_USERS];
    for (int i = 0; i < MAX_USERS; i++)
        dist[i] = -1;

    ArrayQueue queue;
    dist[start] = 0;
    queue.enqueue(start);

    int found = 0;
    int current;
    while (queue.dequeue(current)) {
        if (dist[current] >= 2)
            continue;   // no need to go beyond distance 2

        for (int v = 0; v < userCount; v++) {
            if (adj[current][v] && dist[v] == -1) {
                dist[v] = dist[current] + 1;
                queue.enqueue(v);

                // Exactly two connections away: not the user (dist 0)
                // and not a direct friend (dist 1).
                if (dist[v] == 2 && found < maxOut) {
                    outIdx[found] = v;
                    outMutual[found] = countMutual(start, v);
                    found++;
                }
            }
        }
    }

    // Ranking: selection sort, most mutual friends first (ties: lower ID first)
    for (int i = 0; i < found - 1; i++) {
        int best = i;
        for (int j = i + 1; j < found; j++) {
            bool better = outMutual[j] > outMutual[best] ||
                          (outMutual[j] == outMutual[best] &&
                           users[outIdx[j]].getId() < users[outIdx[best]].getId());
            if (better)
                best = j;
        }
        if (best != i) {
            int t = outIdx[i];    outIdx[i] = outIdx[best];       outIdx[best] = t;
            t = outMutual[i];     outMutual[i] = outMutual[best]; outMutual[best] = t;
        }
    }

    return found;
}
