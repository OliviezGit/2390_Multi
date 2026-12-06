# BRBL_Gen

## Créer le JSON et générer le HEX

1. Lancez [Build_BRBL.cmd](Build_BRBL.cmd).
2. Répondez **O** pour créer un JSON depuis le modèle fournisseur, ou **N** pour utiliser les JSON existants. Pour créer un deuxième profil, relancez la commande.
3. Choisissez le calculateur (**TTC-2038** ou **TTC-2390**) et la version du bootloader proposée par GenBRBL.

Les JSON sont dans `Output\customjson`. La commande génère un HEX dans `Output` pour chaque JSON présent. En cas d’erreur, ouvrez `Output\GenBRBL.html`.

## Chiffrer le JSON

1. Placez les certificats publics `.cer` dans `PersonCertif`. Le destinataire peut créer le sien avec [Create_User_Certificate.cmd](PersonCertif/Create_User_Certificate.cmd) sur son poste Windows.
2. Lancez [Encrypt_BRBL.cmd](Encrypt_BRBL.cmd). La commande crée un `.enc` par JSON et par certificat valide dans `Output\<destinataire>`.
3. Le destinataire ouvre le fichier avec `Unprotect-CmsMessage -Path "<fichier.enc>"` dans PowerShell, sur le poste qui détient la clé privée.
