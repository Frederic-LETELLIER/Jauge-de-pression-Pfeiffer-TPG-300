/////////////////////////////////////////////
// Envoyer vers l'appareil
int TPG300::send_rs232(QString la_commande)
{
  int valeur_retour = 0; // par defaut, on met a 0

  if(port == NULL)
  {
  //  qDebug() << "1a";
      valeur_retour = -1; // Il y a un probleme
    return valeur_retour;        
  }

//  qDebug() << "1port end : " << port->atEnd();
//  qDebug() << "1port bytesAvailable : " << port->bytesAvailable();
//  qDebug() << "1port size : " << port->size();

  // envoi de la commande + <LF> + <CR>
   QString commande = la_commande + "\x0D" + "\x0A";

  QByteArray commandeByte;
  commandeByte = commande.toUtf8();
  //QByteArray commandeByte = commande.toLocal8Bit().data();

  int i = port->write(commandeByte);

    //    qDebug() << "envoi " << commandeByte;
    //  qDebug() << "envoi " << i;

  port->flush();

  if(i != commande.length())
    valeur_retour = -1; // il y a un probleme



  return valeur_retour; // 0 = tout va bien et -1 = probleme
}


/////////////////////////////////////////////
// Recevoir de l'appareil
QString TPG300::receive_rs232(void)
{
  if(port == NULL)
  {
   // qDebug() << "port = NULL";
      return "";
  }


  for(int xyz = 0 ; xyz < 30; xyz++)
  {
    // on regarde s'il y a quelque chose a recuperer
    if( port->bytesAvailable() == 0 && port->size() == 0 )
    {
      // on laise un delai pour voir si on ne recoit vraiment rien
      // Sleep(10); // 10 ms d'attente
      QEventLoop evtLoop;
      QTimer::singleShot(10, &evtLoop, SLOT(quit())); // 10 ms d'attente
      evtLoop.exec();
    }
    else
      break;
  }

  if( port->bytesAvailable() == 0 && port->size() == 0 )
  {
   // qDebug() << "erreur rien a recevoir";
      return "";
  }

   //   qDebug() << "2port end : " << port->atEnd();
   //   qDebug() << "2port bytesAvailable : " << port->bytesAvailable();
   //   qDebug() << "2port size : " << port->size();


  // lecture d'une ligne
  char tableau[260];
  int i = port->readLine ( tableau, 200);  
  if( i > 0) // c'est bon
    tableau[i] = '\0'; // on ferme le texte
  else // pas bon
  {
    tableau[200]='\0';
   // qDebug() << "erreur lecture ligne : i = " << i;
   // qDebug() << "tableau = " << tableau;
      return "";
  }

  
  QString la_commande = tableau;

  for(int xyz = 0 ; xyz < 30; xyz++)
  {
    // tester le dernier caractere de la chaine recue
    if( la_commande.contains("\x0A") == true ) // on est arrive au bout de la phrase
      break;
    else if( la_commande.contains("\x0A") == false ) // on etait pas arrive au bout de la phrase
    {
      //    affichage_moniteur("Le mot etait incomplet  !! reception a nouveau", 1, 0);
      // on laise un delai pour voir si on ne recoit vraiment rien
      // Sleep(10); // 10 ms d'attente
      QEventLoop evtLoop;
      QTimer::singleShot(10, &evtLoop, SLOT(quit())); // 10 ms d'attente
      evtLoop.exec();

      if( port->bytesAvailable() != 0) 
      {
        i = port->readLine ( tableau, 200);  
        if( i > 0) // c'est bon
        {
          tableau[i] = '\0'; // on ferme le texte
          la_commande = la_commande + tableau;
        }
      }
    }
  }

   //   qDebug() << "2d";
  return la_commande; 
}

