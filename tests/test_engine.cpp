#include "../DataStructures.h"
#include "../Utils.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static void testUtils() {
    assert(Utils::cleanString("  Avatar: The Way!  ") == "Avatar: The Way");
    assert(Utils::stringToInt("2026") == 2026);
    assert(Utils::stringToInt(" -42 ") == -42);
    assert(fabs(Utils::stringToDouble("8.75") - 8.75) < 1e-6);
    assert(fabs(Utils::stringToDouble(" -3.5 ") - (-3.5)) < 1e-6);
}

static void testAvlTreeInsertSearchDelete() {
    MovieAVL avl;
    vector<Movie*> owned;
    const vector<string> titles = {
        "Inception", "Avatar", "Memento", "Interstellar", "Dunkirk",
        "Tenet", "Prestige", "Batman Begins", "Oppenheimer", "Following"
    };

    for (size_t i = 0; i < titles.size(); ++i) {
        Movie* m = new Movie(static_cast<int>(i), titles[i], 2000 + static_cast<int>(i), 8.0);
        m->addActor("Actor A");
        m->addGenre("Sci-Fi");
        owned.push_back(m);
        avl.insert(m);
    }

    for (const string& title : titles) {
        Movie* found = avl.search(title);
        assert(found != nullptr);
        assert(found->title == title);
    }
    assert(avl.search("Nonexistent Movie") == nullptr);

    // Delete nodes across leaf, one-child, and two-child cases
    avl.remove("Inception");
    avl.remove("Avatar");
    avl.remove("Tenet");
    assert(avl.search("Inception") == nullptr);
    assert(avl.search("Avatar") == nullptr);
    assert(avl.search("Tenet") == nullptr);
    assert(avl.search("Interstellar") != nullptr);
    assert(avl.search("Oppenheimer") != nullptr);

    for (Movie* m : owned) delete m;
}

static void testHashIndex() {
    MovieHash actorIndex;
    Movie m1(0, "Inception", 2010, 8.8);
    Movie m2(1, "Shutter Island", 2010, 8.2);
    Movie m3(2, "Interstellar", 2014, 8.7);

    actorIndex.insert("Leonardo DiCaprio", &m1);
    actorIndex.insert("Leonardo DiCaprio", &m2);
    actorIndex.insert("Matthew McConaughey", &m3);

    auto leoMovies = actorIndex.searchMovies("Leonardo DiCaprio");
    assert(leoMovies.size() == 2);

    auto mattMovies = actorIndex.searchMovies("Matthew McConaughey");
    assert(mattMovies.size() == 1);
    assert(mattMovies[0]->title == "Interstellar");

    assert(actorIndex.searchMovies("Unknown Actor").empty());
}

static void testGraphRecommendationsShortestPathAndBounds() {
    // Chain of 130 movies to ensure path reconstruction handles > 100 hops safely
    const int n = 130;
    MovieGraph graph(n);
    for (int i = 0; i + 1 < n; ++i) {
        graph.addEdge(i, i + 1);
    }

    // Out-of-bounds and self-edge calls must be safely ignored
    graph.addEdge(-1, 5);
    graph.addEdge(0, n + 10);
    graph.addEdge(3, 3);
    assert(graph.recommendIds(-1).empty());
    assert(graph.recommendIds(n).empty());
    assert(graph.shortestPathIds(-1, 5).empty());
    assert(graph.shortestPathIds(0, n).empty());

    // Recommendations from node 0 should return up to maxResults unique neighbors
    auto recs = graph.recommendIds(0, 5);
    assert(recs.size() == 5);
    assert(recs[0] == 1);

    // Shortest path across all 130 nodes (129 edges, 130 vertices)
    auto path = graph.shortestPathIds(0, n - 1);
    assert(static_cast<int>(path.size()) == n);
    assert(path.front() == 0);
    assert(path.back() == n - 1);

    // Same-node shortest path
    auto selfPath = graph.shortestPathIds(7, 7);
    assert(selfPath.size() == 1 && selfPath[0] == 7);

    // Disconnected graph returns empty path
    MovieGraph disconnected(4);
    disconnected.addEdge(0, 1);
    disconnected.addEdge(2, 3);
    assert(disconnected.shortestPathIds(0, 3).empty());
}

int main() {
    testUtils();
    testAvlTreeInsertSearchDelete();
    testHashIndex();
    testGraphRecommendationsShortestPathAndBounds();
    cout << "All Graph-Based Movie Recommender unit tests passed!" << endl;
    return 0;
}
