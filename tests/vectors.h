/*

Official BIP-0039 test vectors, as linked from the BIP-0039 specification:
https://github.com/trezor/python-mnemonic/blob/b57a5ad77a981e743f4167ab2f7927a55c1e82a8/vectors.json

Only the entropy and the mnemonic are used (this tool does not derive seeds).
Japanese mnemonics are joined with U+3000 in the source file; here every
mnemonic is joined with a single ASCII space, since the test compares the
words, not the separator.

Russian and Turkish vectors are omitted, since those wordlists are not
supported.

*/

#ifndef BIP39_TESTS_VECTORS_H
#define BIP39_TESTS_VECTORS_H

static const struct {
    const char *lang;
    const char *entropy; /* hex */
    const char *phrase;  /* words separated by a single space */
} bip39_vectors[] = {
    { "cs", "00000000000000000000000000000000",
      "abdikace abdikace abdikace abdikace abdikace abdikace abdikace abdikace "
      "abdikace abdikace abdikace agrese" },
    { "cs", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "obrazec znak uznat zubovina zeman skupina zrcadlo vzchopit obrazec znak "
      "uznat zubr" },
    { "cs", "80808080808080808080808080808080",
      "obvinit bageta doma amputace bidlo jedle arogance butik obvinit bageta "
      "doma akce" },
    { "cs", "ffffffffffffffffffffffffffffffff",
      "zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zticha" },
    { "cs", "000000000000000000000000000000000000000000000000",
      "abdikace abdikace abdikace abdikace abdikace abdikace abdikace abdikace "
      "abdikace abdikace abdikace abdikace abdikace abdikace abdikace abdikace "
      "abdikace balonek" },
    { "cs", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "obrazec znak uznat zubovina zeman skupina zrcadlo vzchopit obrazec znak "
      "uznat zubovina zeman skupina zrcadlo vzchopit obrazec zmije" },
    { "cs", "808080808080808080808080808080808080808080808080",
      "obvinit bageta doma amputace bidlo jedle arogance butik obvinit bageta "
      "doma amputace bidlo jedle arogance butik obvinit bezinka" },
    { "cs", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk "
      "zvyk zvyk zvyk zlehka" },
    { "cs", "0000000000000000000000000000000000000000000000000000000000000000",
      "abdikace abdikace abdikace abdikace abdikace abdikace abdikace abdikace "
      "abdikace abdikace abdikace abdikace abdikace abdikace abdikace abdikace "
      "abdikace abdikace abdikace abdikace abdikace abdikace abdikace branka" },
    { "cs", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "obrazec znak uznat zubovina zeman skupina zrcadlo vzchopit obrazec znak "
      "uznat zubovina zeman skupina zrcadlo vzchopit obrazec znak uznat "
      "zubovina zeman skupina zrcadlo veskrze" },
    { "cs", "8080808080808080808080808080808080808080808080808080808080808080",
      "obvinit bageta doma amputace bidlo jedle arogance butik obvinit bageta "
      "doma amputace bidlo jedle arogance butik obvinit bageta doma amputace "
      "bidlo jedle arogance cihla" },
    { "cs", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk "
      "zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zvyk zavolat" },
    { "cs", "9e885d952ad362caeb4efe34a8e91bd2",
      "pokoj jogurt malovat kroupa holub malvice rachot uznat hnout kasa "
      "karamel potupa" },
    { "cs", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "masakr odtok pijavice tajga upravit krmelec krvinka buditel zavinit "
      "lakomec flirt traktor kresba plevel kapitola tlupa paseka ladnost" },
    { "cs", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "migrace iluze pukavec kaktus drogerie hrobka pukavec onehdy suchar "
      "veterina rorejs cukr mihule koza makovice uvozovka oklika inzerce "
      "odhadce zprudka spousta namluvit hrobka obsluha" },
    { "cs", "c0ba5a8e914111210f2bd131f3d5e08d",
      "sledovat ticho potkan dotaz carevna pahorek ihned nikterak hematom "
      "pokrok neochota cvik" },
    { "cs", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "most uvolnit novota usmrtit terapie tehdy litovat filozof radon svrab "
      "surovina zdivo stanice pejsek ukrojit vymizet helma decibel" },
    { "cs", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "poloha koruna dobytek makak domluvit svatba paluba utahovat orlice "
      "jakost sypat podvod barva technika pastelka kurt ikona obvod mokro "
      "recept napnout kabel lord nasadit" },
    { "cs", "23db8160a31d3e0dca3688ed941adbf3",
      "drak uniforma kuna kapka tmel bedna evoluce technika vypustit popadat "
      "rychlost vodstvo" },
    { "cs", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "ochladit silnice exkurze zrnitost jiskra zprudka pstruh tlukot vytasit "
      "valoun najisto kralovat bobek uklidnit helma ubytovna pysk andulka" },
    { "cs", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "bavlna mozaika ofsajd kukla obliba kormidlo monarcha batoh chmura "
      "mdloba makovice obilnice popel pohnutka duchovno panika neuron okupant "
      "rukavice kouzlo stehno badatel sklenice rozchod" },
    { "cs", "f30f8c1da665478f49b001d94c5fc452",
      "zajet nutrie beton kobyla kriket sranda elektron abeceda uboze lump "
      "vzorek potvora" },
    { "cs", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "slezina navzdory odjinud oklika ucho ropucha rohovka zavalit graf "
      "panenka invalida katedra odebrat deska metoda ohryzek graf flotila" },
    { "cs", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "zavalit genetika kapusta tvrdost dopad ujmout zdobit mistr splav "
      "ptactvo fosfor hoch pocit beztak slon poplach mazivo tancovat pravda "
      "uvalit konkurs surovina nazvat vypadat" },
    { "en", "00000000000000000000000000000000",
      "abandon abandon abandon abandon abandon abandon abandon abandon abandon "
      "abandon abandon about" },
    { "en", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "legal winner thank year wave sausage worth useful legal winner thank "
      "yellow" },
    { "en", "80808080808080808080808080808080",
      "letter advice cage absurd amount doctor acoustic avoid letter advice "
      "cage above" },
    { "en", "ffffffffffffffffffffffffffffffff",
      "zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo wrong" },
    { "en", "000000000000000000000000000000000000000000000000",
      "abandon abandon abandon abandon abandon abandon abandon abandon abandon "
      "abandon abandon abandon abandon abandon abandon abandon abandon agent" },
    { "en", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "legal winner thank year wave sausage worth useful legal winner thank "
      "year wave sausage worth useful legal will" },
    { "en", "808080808080808080808080808080808080808080808080",
      "letter advice cage absurd amount doctor acoustic avoid letter advice "
      "cage absurd amount doctor acoustic avoid letter always" },
    { "en", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo "
      "when" },
    { "en", "0000000000000000000000000000000000000000000000000000000000000000",
      "abandon abandon abandon abandon abandon abandon abandon abandon abandon "
      "abandon abandon abandon abandon abandon abandon abandon abandon abandon "
      "abandon abandon abandon abandon abandon art" },
    { "en", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "legal winner thank year wave sausage worth useful legal winner thank "
      "year wave sausage worth useful legal winner thank year wave sausage "
      "worth title" },
    { "en", "8080808080808080808080808080808080808080808080808080808080808080",
      "letter advice cage absurd amount doctor acoustic avoid letter advice "
      "cage absurd amount doctor acoustic avoid letter advice cage absurd "
      "amount doctor acoustic bless" },
    { "en", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo "
      "zoo zoo zoo zoo zoo vote" },
    { "en", "9e885d952ad362caeb4efe34a8e91bd2",
      "ozone drill grab fiber curtain grace pudding thank cruise elder eight "
      "picnic" },
    { "en", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "gravity machine north sort system female filter attitude volume fold "
      "club stay feature office ecology stable narrow fog" },
    { "en", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "hamster diagram private dutch cause delay private meat slide toddler "
      "razor book happy fancy gospel tennis maple dilemma loan word shrug "
      "inflict delay length" },
    { "en", "c0ba5a8e914111210f2bd131f3d5e08d",
      "scheme spot photo card baby mountain device kick cradle pact join "
      "borrow" },
    { "en", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "horn tenant knee talent sponsor spell gate clip pulse soap slush warm "
      "silver nephew swap uncle crack brave" },
    { "en", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "panda eyebrow bullet gorilla call smoke muffin taste mesh discover soft "
      "ostrich alcohol speed nation flash devote level hobby quick inner drive "
      "ghost inside" },
    { "en", "23db8160a31d3e0dca3688ed941adbf3",
      "cat swing flag economy stadium alone churn speed unique patch report "
      "train" },
    { "en", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "light rule cinnamon wrap drastic word pride squirrel upgrade then "
      "income fatal apart sustain crack supply proud access" },
    { "en", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "all hour make first leader extend hole alien behind guard gospel lava "
      "path output census museum junior mass reopen famous sing advance salt "
      "reform" },
    { "en", "f30f8c1da665478f49b001d94c5fc452",
      "vessel ladder alter error federal sibling chat ability sun glass valve "
      "picture" },
    { "en", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "scissors invite lock maple supreme raw rapid void congress muscle "
      "digital elegant little brisk hair mango congress clump" },
    { "en", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "void come effort suffer camp survey warrior heavy shoot primary clutch "
      "crush open amazing screen patrol group space point ten exist slush "
      "involve unfold" },
    { "es", "00000000000000000000000000000000",
      "ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco "
      "abierto" },
    { "es", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "ligero vista talar yogur venta queso yacer trozo ligero vista talar "
      "zafiro" },
    { "es", "80808080808080808080808080808080",
      "lino admitir bolero abrir álbum dejar acelga aprender lino admitir "
      "bolero abogado" },
    { "es", "ffffffffffffffffffffffffffffffff",
      "zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo "
      "yodo" },
    { "es", "000000000000000000000000000000000000000000000000",
      "ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco "
      "ábaco ábaco ábaco ábaco ábaco afición" },
    { "es", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "ligero vista talar yogur venta queso yacer trozo ligero vista talar "
      "yogur venta queso yacer trozo ligero violín" },
    { "es", "808080808080808080808080808080808080808080808080",
      "lino admitir bolero abrir álbum dejar acelga aprender lino admitir "
      "bolero abrir álbum dejar acelga aprender lino alacrán" },
    { "es", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo "
      "zurdo zurdo zurdo zurdo zurdo viejo" },
    { "es", "0000000000000000000000000000000000000000000000000000000000000000",
      "ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco "
      "ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco ábaco "
      "ancla" },
    { "es", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "ligero vista talar yogur venta queso yacer trozo ligero vista talar "
      "yogur venta queso yacer trozo ligero vista talar yogur venta queso "
      "yacer teatro" },
    { "es", "8080808080808080808080808080808080808080808080808080808080808080",
      "lino admitir bolero abrir álbum dejar acelga aprender lino admitir "
      "bolero abrir álbum dejar acelga aprender lino admitir bolero abrir "
      "álbum dejar acelga aumento" },
    { "es", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo "
      "zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo zurdo "
      "varón" },
    { "es", "9e885d952ad362caeb4efe34a8e91bd2",
      "obra diadema gorila farmacia colgar gorra pausa talar cocina duda "
      "dragón optar" },
    { "es", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "gráfico madera muro rutina suelo falso favor añadir variar firma casco "
      "semana fácil neón don sección morder fingir" },
    { "es", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "guion culebra parcela diluir buitre crecer parcela marzo roce tejado "
      "picar azafrán guitarra exilio goloso tabla mando curar loco voto "
      "reparto insecto crecer lince" },
    { "es", "c0ba5a8e914111210f2bd131f3d5e08d",
      "ración sapo opción brinco árbol mismo cueva lamer cigarro obrero "
      "júpiter azufre" },
    { "es", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "honor tabique lata sultán sanidad salón gafas carga payaso rostro "
      "rojizo vena retrato móvil soplar trabajo cifra balde" },
    { "es", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "océano eterno bestia golfo bomba ron moda sur médula danza rueda núcleo "
      "agrio salmón morir ficha cuidar linterna higiene pensar iris diario "
      "ganso jamón" },
    { "es", "23db8160a31d3e0dca3688ed941adbf3",
      "bucle sótano fibra donar seco aire campo salmón trato odio poco "
      "tierra" },
    { "es", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "llaga pudor candil yate detalle voto papá saxofón tribu talla infiel "
      "exponer altivo sonoro cifra solapa pata abuso" },
    { "es", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "águila hoyo maldad fértil libertad estilo historia agudo asilo grosor "
      "goloso leopardo odisea nueve butaca molde lacio mañana plomo exento rey "
      "adicto puño piña" },
    { "es", "f30f8c1da665478f49b001d94c5fc452",
      "urbe lección ajuste enero faena reptil caimán abdomen sobre genio túnel "
      "óptica" },
    { "es", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "rama jeringa logro mando soldado pezuña pésimo vampiro cerrar mojar "
      "cupón dueño llover barro guerra mambo cerrar casero" },
    { "es", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "vampiro célula dos simio bono sondeo vencer haz remar papel castor codo "
      "nivel alarma rapaz ofensa gripe sagaz otro tabaco esfuerzo rojizo "
      "jinete traje" },
    { "fr", "00000000000000000000000000000000",
      "abaisser abaisser abaisser abaisser abaisser abaisser abaisser abaisser "
      "abaisser abaisser abaisser abeille" },
    { "fr", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "implorer visage sonnette voyage véloce pourpre volaille tribunal "
      "implorer visage sonnette voyelle" },
    { "fr", "80808080808080808080808080808080",
      "indexer acompte bolide abrasif agréable dédale abusif appuyer indexer "
      "acompte bolide abolir" },
    { "fr", "ffffffffffffffffffffffffffffffff",
      "zoologie zoologie zoologie zoologie zoologie zoologie zoologie zoologie "
      "zoologie zoologie zoologie voter" },
    { "fr", "000000000000000000000000000000000000000000000000",
      "abaisser abaisser abaisser abaisser abaisser abaisser abaisser abaisser "
      "abaisser abaisser abaisser abaisser abaisser abaisser abaisser abaisser "
      "abaisser adéquat" },
    { "fr", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "implorer visage sonnette voyage véloce pourpre volaille tribunal "
      "implorer visage sonnette voyage véloce pourpre volaille tribunal "
      "implorer vinaigre" },
    { "fr", "808080808080808080808080808080808080808080808080",
      "indexer acompte bolide abrasif agréable dédale abusif appuyer indexer "
      "acompte bolide abrasif agréable dédale abusif appuyer indexer agencer" },
    { "fr", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "zoologie zoologie zoologie zoologie zoologie zoologie zoologie zoologie "
      "zoologie zoologie zoologie zoologie zoologie zoologie zoologie zoologie "
      "zoologie viande" },
    { "fr", "0000000000000000000000000000000000000000000000000000000000000000",
      "abaisser abaisser abaisser abaisser abaisser abaisser abaisser abaisser "
      "abaisser abaisser abaisser abaisser abaisser abaisser abaisser abaisser "
      "abaisser abaisser abaisser abaisser abaisser abaisser abaisser "
      "anaphore" },
    { "fr", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "implorer visage sonnette voyage véloce pourpre volaille tribunal "
      "implorer visage sonnette voyage véloce pourpre volaille tribunal "
      "implorer visage sonnette voyage véloce pourpre volaille studieux" },
    { "fr", "8080808080808080808080808080808080808080808080808080808080808080",
      "indexer acompte bolide abrasif agréable dédale abusif appuyer indexer "
      "acompte bolide abrasif agréable dédale abusif appuyer indexer acompte "
      "bolide abrasif agréable dédale abusif axiome" },
    { "fr", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "zoologie zoologie zoologie zoologie zoologie zoologie zoologie zoologie "
      "zoologie zoologie zoologie zoologie zoologie zoologie zoologie zoologie "
      "zoologie zoologie zoologie zoologie zoologie zoologie zoologie "
      "valable" },
    { "fr", "9e885d952ad362caeb4efe34a8e91bd2",
      "monument dépenser féroce entasser comédie ferveur optique sonnette "
      "codifier discuter dioxyde nerveux" },
    { "fr", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "fiasco ivoire mardi révulsif signal enlever envahir anormal vaisseau "
      "essayer céleste sagesse engager mener différer ruisseau lutter esprit" },
    { "fr", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "flatteur cultiver oisillon destrier brusque crainte oisillon labourer "
      "remède substrat parfumer banquier flèche enclave fémur sombre jongler "
      "damier insigne voguer rasage gomme crainte incendie" },
    { "fr", "c0ba5a8e914111210f2bd131f3d5e08d",
      "prélude routine négation brasier arlequin logique cuivre hiberner "
      "cirque moqueur halte barque" },
    { "fr", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "froid soluble horde sinistre rouge rocheux exiler causer orbite "
      "résineux renfort vaste récolter maison serrure tonique cirer bélier" },
    { "fr", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "mouche embryon bison femme bondir renvoi louer social largeur déborder "
      "rétablir miracle adresse rivière machine époque culminer indice frégate "
      "ouvrage gourmand déposer exulter grappin" },
    { "fr", "23db8160a31d3e0dca3688ed941adbf3",
      "brochure sextuple épisode digérer ruser affecter cantine rivière torse "
      "muscle permuter talisman" },
    { "fr", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "informer poivre capable volcan dénicher voguer offenser ruiner tragique "
      "sortir glace enduire allouer serein cirer semaine opportun abriter" },
    { "fr", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "adverbe fuite jaune épaule imbiber éluder frémir adulte attentif filou "
      "fémur idylle muséum mobile bureau loyal hélium jugement péplum encadrer "
      "rédiger acier posséder pavillon" },
    { "fr", "f30f8c1da665478f49b001d94c5fc452",
      "ultrason hublot agacer éclore englober ravin caféine abandon séduire "
      "farfelu tropical nettoyer" },
    { "fr", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "prétexte grogner instinct jongler sembler paresse papier vaillant "
      "chenille louve cynique dissiper inoculer besogne flairer jeunesse "
      "chenille cellule" },
    { "fr", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "vaillant chance dimanche sécable bonus séparer vecteur forcer raideur "
      "officier censurer cohésion meuble agiter prison mutation filière rincer "
      "novice solitude élargir renfort gronder tornade" },
    { "it", "00000000000000000000000000000000",
      "abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco "
      "abete" },
    { "it", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "mimosa vita sussurro zinco vero saltare zattera ulisse mimosa vita "
      "sussurro zircone" },
    { "it", "80808080808080808080808080808080",
      "misurare afoso bravura accadere alogeno dottore acrilico arazzo "
      "misurare afoso bravura abisso" },
    { "it", "ffffffffffffffffffffffffffffffff",
      "zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa "
      "zerbino" },
    { "it", "000000000000000000000000000000000000000000000000",
      "abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco "
      "abaco abaco abaco abaco abaco agitare" },
    { "it", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "mimosa vita sussurro zinco vero saltare zattera ulisse mimosa vita "
      "sussurro zinco vero saltare zattera ulisse mimosa virulento" },
    { "it", "808080808080808080808080808080808080808080808080",
      "misurare afoso bravura accadere alogeno dottore acrilico arazzo "
      "misurare afoso bravura accadere alogeno dottore acrilico arazzo "
      "misurare allievo" },
    { "it", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa "
      "zuppa zuppa zuppa zuppa zuppa vile" },
    { "it", "0000000000000000000000000000000000000000000000000000000000000000",
      "abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco "
      "abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco abaco "
      "angelo" },
    { "it", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "mimosa vita sussurro zinco vero saltare zattera ulisse mimosa vita "
      "sussurro zinco vero saltare zattera ulisse mimosa vita sussurro zinco "
      "vero saltare zattera tarpare" },
    { "it", "8080808080808080808080808080808080808080808080808080808080808080",
      "misurare afoso bravura accadere alogeno dottore acrilico arazzo "
      "misurare afoso bravura accadere alogeno dottore acrilico arazzo "
      "misurare afoso bravura accadere alogeno dottore acrilico baco" },
    { "it", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa "
      "zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa zuppa "
      "vedetta" },
    { "it", "9e885d952ad362caeb4efe34a8e91bd2",
      "pesista educare imballo formica curvo imbevuto raddoppio sussurro croce "
      "eppure epilogo poligono" },
    { "it", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "immolato mummia oviparo sigla stirpe fonetico fosso appetito vasca "
      "galoppo cigno solubile foderato pargolo enduro sociale ormeggio "
      "galateo" },
    { "it", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "infatti dire pudica elica camola deposito pudica nobile servire taverna "
      "restauro baritono inflitto flacone ilare suonare nastrare dito montato "
      "vulcano scrutinio lisca deposito mirtillo" },
    { "it", "c0ba5a8e914111210f2bd131f3d5e08d",
      "sarto smottato podismo burlone aria omissione dipolo marmo coricato "
      "peso malto basso" },
    { "it", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "italia sultano meccanico strappo smeraldo sipario gommone chimera "
      "raffica sforzato sfamato vendemmia segnalato oscurare staffa trio "
      "cordata benda" },
    { "it", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "piacere feudo bisonte ignorato brevetto sfida onorevole stufo nulla "
      "docente sfuso perbene albo sinusoide orologio fulmine diradare mitezza "
      "iride rata londra egoismo gravoso luce" },
    { "it", "23db8160a31d3e0dca3688ed941adbf3",
      "calmo statuto fucsia energia sodale aliante cedibile sinusoide trovare "
      "pila rinnovo tiro" },
    { "it", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "modulo rubizzo cefalo zavorra economia vulcano prudente soccorso tuta "
      "svedese limitare fluente amico srotolato cordata sportivo querela "
      "accusato" },
    { "it", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "alcolico lacrima muto frigo michele fessura irrigato alce ateismo "
      "incendio ilare metallo pilifero pergamena canotto opposto manovra "
      "nemmeno rimorchio fisico selettivo aforisma sabotato riciclato" },
    { "it", "f30f8c1da665478f49b001d94c5fc452",
      "utopia melodia allegro evoluto folata scuola carisma abbaglio spillato "
      "guanto unificato pollice" },
    { "it", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "satira lusinga mordere nastrare sposo responso replica varcato colza "
      "opinione distanza erario monetario bici india narice colza cilindro" },
    { "it", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "varcato codice enzima spessore brillante squillo vento insieme scoprire "
      "prugna circa cruciale peccato allusivo savio pilota inarcare simulato "
      "precluso sugo fegato sfamato lusso trono" },
    { "ja", "00000000000000000000000000000000",
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あおぞら" },
    { "ja", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "そつう れきだい ほんやく わかす りくつ ばいか ろせん やちん そつう "
      "れきだい ほんやく わかめ" },
    { "ja", "80808080808080808080808080808080",
      "そとづら あまど おおう あこがれる いくぶん けいけん あたえる いよく "
      "そとづら あまど おおう あかちゃん" },
    { "ja", "ffffffffffffffffffffffffffffffff",
      "われる われる われる われる われる われる われる われる われる われる "
      "われる ろんぶん" },
    { "ja", "000000000000000000000000000000000000000000000000",
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あらいぐま" },
    { "ja", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "そつう れきだい ほんやく わかす りくつ ばいか ろせん やちん そつう "
      "れきだい ほんやく わかす りくつ ばいか ろせん やちん そつう れいぎ" },
    { "ja", "808080808080808080808080808080808080808080808080",
      "そとづら あまど おおう あこがれる いくぶん けいけん あたえる いよく "
      "そとづら あまど おおう あこがれる いくぶん けいけん あたえる いよく "
      "そとづら いきなり" },
    { "ja", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "われる われる われる われる われる われる われる われる われる われる "
      "われる われる われる われる われる われる われる りんご" },
    { "ja", "0000000000000000000000000000000000000000000000000000000000000000",
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あいこくしん あいこくしん あいこくしん "
      "あいこくしん あいこくしん あいこくしん いってい" },
    { "ja", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "そつう れきだい ほんやく わかす りくつ ばいか ろせん やちん そつう "
      "れきだい ほんやく わかす りくつ ばいか ろせん やちん そつう れきだい "
      "ほんやく わかす りくつ ばいか ろせん まんきつ" },
    { "ja", "8080808080808080808080808080808080808080808080808080808080808080",
      "そとづら あまど おおう あこがれる いくぶん けいけん あたえる いよく "
      "そとづら あまど おおう あこがれる いくぶん けいけん あたえる いよく "
      "そとづら あまど おおう あこがれる いくぶん けいけん あたえる うめる" },
    { "ja", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "われる われる われる われる われる われる われる われる われる われる "
      "われる われる われる われる われる われる われる われる われる われる "
      "われる われる われる らいう" },
    { "ja", "9e885d952ad362caeb4efe34a8e91bd2",
      "ておくれ げざん しねま こりる きぼう しねん ななおし ほんやく きない "
      "けむり けまり てんない" },
    { "ja", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "しはつ たいちょう ちめいど ひりつ ほくろ こやく こんかい いひん "
      "よろしい さくら がはく ふっかつ こまる つごう けぬき ふすま ちから "
      "さくし" },
    { "ja", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "しやくしょ くちこみ どんぶり けつじょ おとしもの くうぐん どんぶり "
      "たずさわる ひたむき みうち にほん うわさ しゃけん このよ じどう ほめる "
      "たいよう くふう そんちょう ろくが はんこ せあぶら くうぐん そっこう" },
    { "ja", "c0ba5a8e914111210f2bd131f3d5e08d",
      "はいち ふかい てんすう おさない いろえんぴつ だんち くださる せんちょう "
      "きさらぎ てきとう せもたれ うんどう" },
    { "ja", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "すいえい ほとんど せんやく ほしい ふうふ ひんそう ざんしょ がちょう "
      "なにわ ひはん ひつじゅひん られつ はんぼうき ちそう ほいく めだつ "
      "きさま えがお" },
    { "ja", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "てそう こつこつ えんちょう じてん おおや ぴっちり だんねつ ほそく "
      "たなばた くらべる ひまん ていき あんい ひんしゅ ちきん ざいげん "
      "くたびれる そなえる しんか にいがた せきむ けしょう しあさって せたい" },
    { "ja", "23db8160a31d3e0dca3688ed941adbf3",
      "おたく ほうりつ さいかい げねつ ふせい いいだす かいてん ひんしゅ "
      "もえる てのひら ねいき むいか" },
    { "ja", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "そむく のぞく かいふく ろてん げきやく ろくが ともだち ふじみ やおや "
      "まかせる すらすら こぼれる いぜん へんたい きさま へきが なたでここ "
      "あさひ" },
    { "ja", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "あんぜん すうじつ たいふう こんぽん そこそこ こたつ しんせいじ あんこ "
      "うしなう しまる じどう そうり てはい ていし おめでとう たんまつ "
      "せんげん たおる ぬめり このまま ひいき あまい のらねこ にんそう" },
    { "ja", "f30f8c1da665478f49b001d94c5fc452",
      "ようきゅう そあく いきおい こうつう こもじ はんだん おんしゃ あいさつ "
      "へいたく しすう ゆうびんきょく てんぷら" },
    { "ja", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "はえる せっさたくま そんみん たいよう へこむ になう にっさん よゆう "
      "きあつ だんぼう くねくね けらい そんけい えほうまき しゃうん たいむ "
      "きあつ かぶか" },
    { "ja", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "よゆう かんけい けぶかい へいこう おかず べんごし りえき じゆう はんい "
      "ともる かほご きぬごし つみき いきる はかる てふだ しほう ひろう "
      "とくてん ほったん こさめ ひつじゅひん せつぞく めんどう" },
    { "ko", "00000000000000000000000000000000",
      "가격 가격 가격 가격 가격 가격 가격 가격 가격 "
      "가격 가격 가능" },
    { "ko", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "실장 활동 큰절 흔적 형제 제대로 훈련 한글 "
      "실장 활동 큰절 흔히" },
    { "ko", "80808080808080808080808080808080",
      "실현 감소 기법 가상 걱정 무슨 가족 공간 "
      "실현 감소 기법 가득" },
    { "ko", "ffffffffffffffffffffffffffffffff",
      "힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 "
      "힘껏 힘껏 힘껏 흑백" },
    { "ko", "000000000000000000000000000000000000000000000000",
      "가격 가격 가격 가격 가격 가격 가격 가격 가격 "
      "가격 가격 가격 가격 가격 가격 가격 가격 "
      "강도" },
    { "ko", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "실장 활동 큰절 흔적 형제 제대로 훈련 한글 "
      "실장 활동 큰절 흔적 형제 제대로 훈련 한글 "
      "실장 환갑" },
    { "ko", "808080808080808080808080808080808080808080808080",
      "실현 감소 기법 가상 걱정 무슨 가족 공간 "
      "실현 감소 기법 가상 걱정 무슨 가족 공간 "
      "실현 거액" },
    { "ko", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 "
      "힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 "
      "힘껏 화살" },
    { "ko", "0000000000000000000000000000000000000000000000000000000000000000",
      "가격 가격 가격 가격 가격 가격 가격 가격 가격 "
      "가격 가격 가격 가격 가격 가격 가격 가격 가격 "
      "가격 가격 가격 가격 가격 계단" },
    { "ko", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "실장 활동 큰절 흔적 형제 제대로 훈련 한글 "
      "실장 활동 큰절 흔적 형제 제대로 훈련 한글 "
      "실장 활동 큰절 흔적 형제 제대로 훈련 "
      "통로" },
    { "ko", "8080808080808080808080808080808080808080808080808080808080808080",
      "실현 감소 기법 가상 걱정 무슨 가족 공간 "
      "실현 감소 기법 가상 걱정 무슨 가족 공간 "
      "실현 감소 기법 가상 걱정 무슨 가족 구속" },
    { "ko", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 "
      "힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 "
      "힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 힘껏 "
      "허용" },
    { "ko", "9e885d952ad362caeb4efe34a8e91bd2",
      "원고 물질 생일 부산 마요네즈 생활 일찍 "
      "큰절 동화책 반성 반드시 의식" },
    { "ko", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "서비스 알코올 오로지 착각 카운터 부근 부정 "
      "고양이 허락 비디오 단맛 체온 본인 완전 바람 "
      "철학 영하 비닐" },
    { "ko", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "설렁탕 모범 일곱 민간 낙엽 매스컴 일곱 "
      "언어 지진 통장 잠시 국제 설문 복도 생방송 "
      "큰딸 약수 목소리 아직 횡단보도 중독 수필 "
      "매스컴 실컷" },
    { "ko", "c0ba5a8e914111210f2bd131f3d5e08d",
      "제주도 처음 의견 김밥 공부 연출 모델 시장 "
      "대합실 원래 시금치 군인" },
    { "ko", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "소음 큰길 식당 커튼 책임 창구 사흘 다양성 "
      "일행 질병 진급 혈액 증가 예산 치약 하룻밤 "
      "대한민국 그날" },
    { "ko", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "월급 보너스 금고 생물 기분 진리 열매 콘서트 "
      "에어컨 몸무게 집중 우체국 강제 창고 영혼 "
      "분필 모든 심리 소나기 자랑 순서 미디어 삼십 "
      "술집" },
    { "ko", "23db8160a31d3e0dca3688ed941adbf3",
      "나들이 침대 분야 바이러스 첫날 개선 논문 "
      "창고 하필 윗사람 저고리 팩스" },
    { "ko", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "씨름 정도 놀이 훨씬 물결 횡단보도 인천 "
      "철저히 학비 킬로 수염 본격적 결심 취업 "
      "대한민국 출연 일정 가운데" },
    { "ko", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "개구리 속담 액수 북한 실내 병아리 소망 같이 "
      "관찰 선물 생방송 신용 유난히 운반 남대문 "
      "열차 시설 양주 재판 보편적 증세 감기 정오 "
      "장미" },
    { "ko", "f30f8c1da665478f49b001d94c5fc452",
      "해결 식초 거실 백성 볼펜 중세 냄새 가끔 "
      "출근 상인 한번 의심" },
    { "ko", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "제한 스위치 아프리카 약수 출입 잠수함 잔디 "
      "향상 당장 열정 목록 반장 아시아 그토록 "
      "선풍기 약간 당장 단순" },
    { "ko", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "향상 담배 박수 추측 기술 충분히 협력 성적 "
      "줄무늬 인체 단위 딸아이 왼손 거짓 조깅 유명 "
      "석사 참석 이야기 크림 변동 진급 스케이트 "
      "하지만" },
    { "pt", "00000000000000000000000000000000",
      "abacate abacate abacate abacate abacate abacate abacate abacate abacate "
      "abacate abacate abater" },
    { "pt", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "imitador vinheta sogro xerife veleiro pomar volumoso tratador imitador "
      "vinheta sogro xingar" },
    { "pt", "80808080808080808080808080808080",
      "inalador acirrar barulho abotoar afivelar coruja abutre amostra "
      "inalador acirrar barulho abduzir" },
    { "pt", "ffffffffffffffffffffffffffffffff",
      "zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido "
      "zumbido zumbido xeque" },
    { "pt", "000000000000000000000000000000000000000000000000",
      "abacate abacate abacate abacate abacate abacate abacate abacate abacate "
      "abacate abacate abacate abacate abacate abacate abacate abacate "
      "acumular" },
    { "pt", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "imitador vinheta sogro xerife veleiro pomar volumoso tratador imitador "
      "vinheta sogro xerife veleiro pomar volumoso tratador imitador viga" },
    { "pt", "808080808080808080808080808080808080808080808080",
      "inalador acirrar barulho abotoar afivelar coruja abutre amostra "
      "inalador acirrar barulho abotoar afivelar coruja abutre amostra "
      "inalador afastar" },
    { "pt", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido "
      "zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido "
      "viaduto" },
    { "pt", "0000000000000000000000000000000000000000000000000000000000000000",
      "abacate abacate abacate abacate abacate abacate abacate abacate abacate "
      "abacate abacate abacate abacate abacate abacate abacate abacate abacate "
      "abacate abacate abacate abacate abacate alinhar" },
    { "pt", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "imitador vinheta sogro xerife veleiro pomar volumoso tratador imitador "
      "vinheta sogro xerife veleiro pomar volumoso tratador imitador vinheta "
      "sogro xerife veleiro pomar volumoso sucata" },
    { "pt", "8080808080808080808080808080808080808080808080808080808080808080",
      "inalador acirrar barulho abotoar afivelar coruja abutre amostra "
      "inalador acirrar barulho abotoar afivelar coruja abutre amostra "
      "inalador acirrar barulho abotoar afivelar coruja abutre asilado" },
    { "pt", "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido "
      "zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido zumbido "
      "zumbido zumbido zumbido zumbido zumbido validade" },
    { "pt", "9e885d952ad362caeb4efe34a8e91bd2",
      "mexicano crosta farpa empolgar chatice fartura olaria sogro centeio "
      "defesa dedal multar" },
    { "pt", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "fazenda invasor magreza repolho separado emenda enchente amassar "
      "valente enxerto cachorro roteiro eliminar marinho deboche rodovia "
      "locutor envolver" },
    { "pt", "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "filho comentar obrigado cunhado biologia clone obrigado julgador "
      "rebolar sufixo pacote atingir filtrar edital fardado siri janta "
      "conhecer inibido vogal quiosque genoma clone impor" },
    { "pt", "c0ba5a8e914111210f2bd131f3d5e08d",
      "pote ringue muda benzer andaime levitar comando guloso carreira micro "
      "grilo atracar" },
    { "pt", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "frieza sirene hibernar setembro rigidez retalho exagero cabana oliveira "
      "refugiar recrutar vazar ramal lousa segmento tocha carpete autoria" },
    { "pt", "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "mimado drible baioneta fantoche bastante redonda ligeiro simpatia "
      "lamber copeiro reitor mensagem adeus resumir lombo enraizar combinar "
      "inapto fosco orfanato gincana cubano exibir global" },
    { "pt", "23db8160a31d3e0dca3688ed941adbf3",
      "bifocal semanal enlatar debulhar roedor adquirir branco resumir tora "
      "modular patrono tangente" },
    { "pt", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "indeciso pires braveza vontade criada vogal nutrir rodeio toxina "
      "soletrar gelo elaborar ajudar sediado carpete sarjeta oficina "
      "abreviar" },
    { "pt", "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "adjetivo fugir irritado engenho iluminar dourado fralda aditivo aprovar "
      "ferrugem fardado ignorado moeda mesada bisneto linda guache jejum "
      "pastel ecologia rapel acionado pneu palmada" },
    { "pt", "f30f8c1da665478f49b001d94c5fc452",
      "turbo hoje aeronave diagrama embargo rachar bochecha abaixo sanidade "
      "extinto tridente mundial" },
    { "pt", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "povoar gorjeta injetar janta saturar paciente ovelha vaidoso cancelar "
      "limpador confuso degelo inflamar avisar ficheiro italiano cancelar "
      "cacique" },
    { "pt", "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "vaidoso calota decote sambar batida seda vazio flora queda nuvem "
      "cadeado certeiro matinal afetivo praxe moinho feno resgatar nervoso "
      "sintonia dobrador recrutar gorro tonel" },
    { "zh_cn", "00000000000000000000000000000000",
      "的 的 的 的 的 的 的 的 的 的 的 在" },
    { "zh_cn", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "枪 疫 霉 尝 俩 闹 饿 贤 枪 疫 霉 卿" },
    { "zh_cn", "80808080808080808080808080808080",
      "壤 对 据 人 三 谈 我 表 壤 对 据 不" },
    { "zh_cn", "ffffffffffffffffffffffffffffffff",
      "歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 逻" },
    { "zh_cn", "000000000000000000000000000000000000000000000000",
      "的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 动" },
    { "zh_cn", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "枪 疫 霉 尝 俩 闹 饿 贤 枪 疫 霉 尝 俩 闹 饿 贤 枪 殿" },
    { "zh_cn", "808080808080808080808080808080808080808080808080",
      "壤 对 据 人 三 谈 我 表 壤 对 据 人 三 谈 我 表 壤 民" },
    { "zh_cn", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 裕" },
    { "zh_cn",
      "0000000000000000000000000000000000000000000000000000000000000000",
      "的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 "
      "性" },
    { "zh_cn",
      "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "枪 疫 霉 尝 俩 闹 饿 贤 枪 疫 霉 尝 俩 闹 饿 贤 枪 疫 霉 尝 俩 闹 饿 "
      "搭" },
    { "zh_cn",
      "8080808080808080808080808080808080808080808080808080808080808080",
      "壤 对 据 人 三 谈 我 表 壤 对 据 人 三 谈 我 表 壤 对 据 人 三 谈 我 "
      "五" },
    { "zh_cn",
      "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 "
      "佳" },
    { "zh_cn", "9e885d952ad362caeb4efe34a8e91bd2",
      "蒙 台 脱 纪 构 硫 浆 霉 感 仅 鱼 汤" },
    { "zh_cn", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "父 泥 炼 胁 鞋 控 载 政 惨 逐 整 碗 环 惯 案 棒 订 移" },
    { "zh_cn",
      "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "宁 照 违 材 交 养 违 野 悉 偷 梅 设 贵 帝 鲜 仰 圈 首 荷 钩 隙 抓 养 "
      "熟" },
    { "zh_cn", "c0ba5a8e914111210f2bd131f3d5e08d",
      "伐 旱 泡 口 线 揭 县 杨 断 芳 额 件" },
    { "zh_cn", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "福 惜 怀 叔 筋 酵 货 科 牙 冒 辈 罩 悬 耕 浇 呵 连 级" },
    { "zh_cn",
      "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "仪 未 九 茶 队 梯 妇 孤 托 病 泉 贺 产 绘 吹 测 局 碳 征 墨 晶 帮 息 "
      "延" },
    { "zh_cn", "23db8160a31d3e0dca3688ed941adbf3",
      "济 扶 块 言 穗 定 万 绘 姻 逃 颗 焰" },
    { "zh_cn", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "虑 铺 目 祸 英 钩 尤 添 醇 嘛 触 独 起 赋 连 剪 邦 中" },
    { "zh_cn",
      "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "而 怕 夏 客 盖 古 松 面 解 谓 鲜 唯 障 烯 共 吴 永 丁 赤 副 醒 分 猛 "
      "埔" },
    { "zh_cn", "f30f8c1da665478f49b001d94c5fc452",
      "昏 途 所 够 请 乃 风 一 雕 缺 垫 阀" },
    { "zh_cn", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "瓶 顾 床 圈 倡 励 炭 柄 且 招 价 紧 折 将 乎 硬 且 空" },
    { "zh_cn",
      "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "柄 需 固 姆 色 斥 霍 握 宾 琴 况 团 抵 经 摸 郭 沙 鸣 拖 妙 阳 辈 掉 "
      "迁" },
    { "zh_tw", "00000000000000000000000000000000",
      "的 的 的 的 的 的 的 的 的 的 的 在" },
    { "zh_tw", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "槍 疫 黴 嘗 倆 鬧 餓 賢 槍 疫 黴 卿" },
    { "zh_tw", "80808080808080808080808080808080",
      "壤 對 據 人 三 談 我 表 壤 對 據 不" },
    { "zh_tw", "ffffffffffffffffffffffffffffffff",
      "歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 邏" },
    { "zh_tw", "000000000000000000000000000000000000000000000000",
      "的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 動" },
    { "zh_tw", "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "槍 疫 黴 嘗 倆 鬧 餓 賢 槍 疫 黴 嘗 倆 鬧 餓 賢 槍 殿" },
    { "zh_tw", "808080808080808080808080808080808080808080808080",
      "壤 對 據 人 三 談 我 表 壤 對 據 人 三 談 我 表 壤 民" },
    { "zh_tw", "ffffffffffffffffffffffffffffffffffffffffffffffff",
      "歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 裕" },
    { "zh_tw",
      "0000000000000000000000000000000000000000000000000000000000000000",
      "的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 的 "
      "性" },
    { "zh_tw",
      "7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f7f",
      "槍 疫 黴 嘗 倆 鬧 餓 賢 槍 疫 黴 嘗 倆 鬧 餓 賢 槍 疫 黴 嘗 倆 鬧 餓 "
      "搭" },
    { "zh_tw",
      "8080808080808080808080808080808080808080808080808080808080808080",
      "壤 對 據 人 三 談 我 表 壤 對 據 人 三 談 我 表 壤 對 據 人 三 談 我 "
      "五" },
    { "zh_tw",
      "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff",
      "歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 歇 "
      "佳" },
    { "zh_tw", "9e885d952ad362caeb4efe34a8e91bd2",
      "蒙 台 脫 紀 構 硫 漿 黴 感 僅 魚 湯" },
    { "zh_tw", "6610b25967cdcca9d59875f5cb50b0ea75433311869e930b",
      "父 泥 煉 脅 鞋 控 載 政 慘 逐 整 碗 環 慣 案 棒 訂 移" },
    { "zh_tw",
      "68a79eaca2324873eacc50cb9c6eca8cc68ea5d936f98787c60c7ebc74e6ce7c",
      "寧 照 違 材 交 養 違 野 悉 偷 梅 設 貴 帝 鮮 仰 圈 首 荷 鉤 隙 抓 養 "
      "熟" },
    { "zh_tw", "c0ba5a8e914111210f2bd131f3d5e08d",
      "伐 旱 泡 口 線 揭 縣 楊 斷 芳 額 件" },
    { "zh_tw", "6d9be1ee6ebd27a258115aad99b7317b9c8d28b6d76431c3",
      "福 惜 懷 叔 筋 酵 貨 科 牙 冒 輩 罩 懸 耕 澆 呵 連 級" },
    { "zh_tw",
      "9f6a2878b2520799a44ef18bc7df394e7061a224d2c33cd015b157d746869863",
      "儀 未 九 茶 隊 梯 婦 孤 托 病 泉 賀 產 繪 吹 測 局 碳 徵 墨 晶 幫 息 "
      "延" },
    { "zh_tw", "23db8160a31d3e0dca3688ed941adbf3",
      "濟 扶 塊 言 穗 定 萬 繪 姻 逃 顆 焰" },
    { "zh_tw", "8197a4a47f0425faeaa69deebc05ca29c0a5b5cc76ceacc0",
      "慮 鋪 目 禍 英 鉤 尤 添 醇 嘛 觸 獨 起 賦 連 剪 邦 中" },
    { "zh_tw",
      "066dca1a2bb7e8a1db2832148ce9933eea0f3ac9548d793112d9a95c9407efad",
      "而 怕 夏 客 蓋 古 松 面 解 謂 鮮 唯 障 烯 共 吳 永 丁 赤 副 醒 分 猛 "
      "埔" },
    { "zh_tw", "f30f8c1da665478f49b001d94c5fc452",
      "昏 途 所 夠 請 乃 風 一 雕 缺 墊 閥" },
    { "zh_tw", "c10ec20dc3cd9f652c7fac2f1230f7a3c828389a14392f05",
      "瓶 顧 床 圈 倡 勵 炭 柄 且 招 價 緊 折 將 乎 硬 且 空" },
    { "zh_tw",
      "f585c11aec520db57dd353c69554b21a89b20fb0650966fa0a9d6f74fd989d8f",
      "柄 需 固 姆 色 斥 霍 握 賓 琴 況 團 抵 經 摸 郭 沙 鳴 拖 妙 陽 輩 掉 "
      "遷" },
};

#endif /* BIP39_TESTS_VECTORS_H */
