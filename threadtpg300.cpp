#include "threadtpg300.h"

#include "tpg300.h"

void RenderThread::run()
{
  etat = 0;

  // on lance une boucle infinie
  while(1)
  {

    if(etat == 0)
    {

/*
      Sleep(100); // 100 ms d'attente
      // Mauvaise solution pour Linux

      QTest::qWait( 100 ); // 100 ms d'attente
      // Marche pas

      QTest::qSleep(100); // 100 ms d'attente
      // Marche pas

      QThread::msleep(100); // 100 ms d'attente
      Fonctionne

      QEventLoop evtLoop;
      QTimer::singleShot(100, &evtLoop, SLOT(quit()));
      evtLoop.exec();
*/
      QEventLoop evtLoop;
      QTimer::singleShot(100, &evtLoop, SLOT(quit())); // 100 ms d'attente
      evtLoop.exec();
    }


    else if(etat == 1)
    {
      sleep(pt->fenetre_parametres.communique_delai()); // delai d'attente en secondes

      event1 = new QEvent((QEvent::Type)(1)); // Faire la mesure
      QCoreApplication::postEvent(this,event1);      
    }

  } // fin du while(1)

}


///////////////////////////////////////////
// se declenche quand des evenements sont recus
bool RenderThread::event(QEvent *evenement)
{
  if( evenement->type() == (QEvent::Type)(1))
    pt->mesure(); // Lance la mesure

  return true;
}
