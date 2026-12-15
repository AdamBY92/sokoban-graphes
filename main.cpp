#include "Maze.h"
#include "GraphicAllegro5.h"
#include "Bfs.h"
#include "BruteForce.h"
#include "DeadlockDetector.h"
#include "Dfs.h"
#include "AStar.h"
#include "BestFirst.h"

GraphicAllegro5 graphic(1024, 768);

int main()
{
    const std::string level = "levels/Easy1.txt";
    Maze m(level);
    auto casesMortes = detecterCasesMortes(m);
    m.setCasesMortes(casesMortes); // pour qu'elles s'affichent en rouge

    graphic.show();

    while (!graphic.keyGet(ALLEGRO_KEY_ESCAPE) && !graphic.keyGet(ALLEGRO_KEY_Q))
    {
        // Move player
        if (graphic.keyGet(ALLEGRO_KEY_UP)) m.updatePlayer(TOP);
        if (graphic.keyGet(ALLEGRO_KEY_DOWN)) m.updatePlayer(BOTTOM);
        if (graphic.keyGet(ALLEGRO_KEY_LEFT)) m.updatePlayer(LEFT);
        if (graphic.keyGet(ALLEGRO_KEY_RIGHT)) m.updatePlayer(RIGHT);

        if (graphic.keyGet(ALLEGRO_KEY_C))
        {
            // Check if the level is solved
            if (m.isSolution()) { std::cout << "Level solved !" << std::endl; }
            else { std::cout << "Level not solved !" << std::endl; }
        }

        if (graphic.keyGet(ALLEGRO_KEY_P))
        {
            auto resultat = bfs(m);
            if (resultat.solutionTrouvee)
            {
                std::cout << "Solution trouvee en " << resultat.solution.size()
                           << " coups (" << resultat.nbEtatsExplores << " etats explores)" << std::endl;
                m.playSolution(graphic, resultat.solution);
            }
            else
            {
                std::cout << "Pas de solution trouvee !" << std::endl;
            }
        }

        if (graphic.keyGet(ALLEGRO_KEY_B))
        {
            auto resultat = bruteForce(m, 12); // profondeur max = 12 coups
            if (resultat.solutionTrouvee)
            {
                std::cout << "Brute force : solution en " << resultat.solution.size()
                           << " coups (" << resultat.nbEtatsExplores << " etats explores)" << std::endl;
                m.playSolution(graphic, resultat.solution);
            }
            else
            {
                std::cout << "Brute force : pas de solution trouvee (augmente profondeurMax)" << std::endl;
            }
        }

        if (graphic.keyGet(ALLEGRO_KEY_F))
        {
            auto resultat = dfs(m);
            if (resultat.solutionTrouvee)
            {
                std::cout << "DFS : solution en " << resultat.solution.size()
                           << " coups (" << resultat.nbEtatsExplores << " etats explores)" << std::endl;
                m.playSolution(graphic, resultat.solution);
            }
            else
            {
                std::cout << "DFS : pas de solution trouvee !" << std::endl;
            }
        }

        if (graphic.keyGet(ALLEGRO_KEY_G))
        {
            auto resultat = bestFirstSearch(m);
            if (resultat.solutionTrouvee)
            {
                std::cout << "Best First : solution en " << resultat.solution.size()
                           << " coups (" << resultat.nbEtatsExplores << " etats explores)" << std::endl;
                m.playSolution(graphic, resultat.solution);
            }
            else
            {
                std::cout << "Best First : pas de solution trouvee !" << std::endl;
            }
        }

        if (graphic.keyGet(ALLEGRO_KEY_A))
        {
            auto resultat = aStar(m);
            if (resultat.solutionTrouvee)
            {
                std::cout << "A* : solution en " << resultat.solution.size()
                           << " coups (" << resultat.nbEtatsExplores << " etats explores)" << std::endl;
                m.playSolution(graphic, resultat.solution);
            }
            else
            {
                std::cout << "A* : pas de solution trouvee !" << std::endl;
            }
        }

        if (graphic.keyGet(ALLEGRO_KEY_D))
        {
            if (estEnDeadlock(m, casesMortes))
                std::cout << "DEADLOCK detecte ! Une caisse est coincee." << std::endl;
            else
                std::cout << "Pas de deadlock pour l'instant." << std::endl;
        }

        if (graphic.keyGet(ALLEGRO_KEY_R))
        {
            // Reload the level
            m = Maze(level);
            casesMortes = detecterCasesMortes(m); // meme niveau, mais on recalcule par securite
            m.setCasesMortes(casesMortes);
        }

        // Display on screen (double buffer)
        graphic.clear();
        m.draw(graphic);
        graphic.display();
    }

    return 0;
}
