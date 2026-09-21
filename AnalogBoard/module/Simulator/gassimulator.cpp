#include "gassimulator.h"

GasSimulator::GasSimulator(QObject *parent)
    : QObject{parent}
{

    demoCounterGas = 0;

}

void GasSimulator::start()
{
    Gas();

}

void GasSimulator::Gas()
{

    switch (demoCounterGas++) {
    case 0:
        gasSig.append (3.4);
        break;
    case 1:
        gasSig.append (4.08);
        break;
    case 2:
        gasSig.append (4.45);
        break;
    case 3:
        gasSig.append (4.49);
        break;
    case 4:
        gasSig.append (4.55);
        break;
    case 5:
        gasSig.append (4.59);
        break;
    case 6:
        gasSig.append (4.65);
        break;
    case 7:
        gasSig.append (4.73);
        break;
    case 8:
        gasSig.append (4.75);
        break;
    case 9:
        gasSig.append (4.77);
        break;
    case 10:
        gasSig.append (4.77);
        break;
    case 11:
        gasSig.append (4.77);
        break;
    case 12:
        gasSig.append (4.77);
        break;
    case 13:
        gasSig.append (4.77);
        break;
    case 14:
        gasSig.append (4.79);
        break;
    case 15:
        gasSig.append (4.79);
        break;
    case 16:
        gasSig.append (4.81);
        break;
    case 17:
        gasSig.append (4.81);
        break;
    case 18:
        gasSig.append (4.83);
        break;
    case 19:
        gasSig.append (4.83);
        break;
    case 20:
        gasSig.append (4.85);
        break;
    case 21:
        gasSig.append (4.89);
        break;
    case 22:
        gasSig.append (4.91);
        break;
    case 23:
        gasSig.append (4.91);
        break;
    case 24:
        gasSig.append (4.91);
        break;
    case 25:
        gasSig.append (4.93);
        break;
    case 26:
        gasSig.append (4.93);
        break;
    case 27:
        gasSig.append (4.93);
        break;
    case 28:
        gasSig.append (4.93);
        break;
    case 29:
        gasSig.append (4.97);
        break;
    case 30:
        gasSig.append (4.97);
        break;
    case 31:
        gasSig.append (4.99);
        break;
    case 32:
        gasSig.append (4.99);
        break;
    case 33:
        gasSig.append (5.01);
        break;
    case 34:
        gasSig.append (5.05);
        break;
    case 35:
        gasSig.append (5.05);
        break;
    case 36:
        gasSig.append (5.1);
        break;
    case 37:
        gasSig.append (5.1);
        break;
    case 38:
        gasSig.append (5.1);
        break;
    case 39:
        gasSig.append (5.07);
        break;
    case 40:
        gasSig.append (4.81);
        break;
    case 41:
        gasSig.append (3.66);
        break;
    case 42:
        gasSig.append (1.37);
        break;
    case 43:
        gasSig.append (0.7);
        break;
    case 44:
        gasSig.append (0.4);
        break;
    case 45:
        gasSig.append (0.26);
        break;
    case 46:
        gasSig.append (0.16);
        break;
    case 47:
        gasSig.append (0.12);
        break;
    case 48:
        gasSig.append (0);
        break;
    case 49:
        gasSig.append (0.02);
        break;
    case 50:
        gasSig.append (0.04);
        break;
    case 51:
        gasSig.append (0.08);
        break;
    case 52:
        gasSig.append (0.08);
        break;
    case 53:
        gasSig.append (0.1);
        break;
    case 54:
        gasSig.append (0.1);
        break;
    case 55:
        gasSig.append (0.1);
        break;
    case 56:
        gasSig.append (0.12);
        break;
    case 57:
        gasSig.append (0.1);
        break;
    case 58:
        gasSig.append (0.1);
        break;
    case 59:
        gasSig.append (0.08);
        break;
    case 60:
        gasSig.append (0.08);
        break;
    case 61:
        gasSig.append (0.08);
        break;
    case 62:
        gasSig.append (0.06);
        break;
    case 63:
        gasSig.append (0.06);
        break;
    case 64:
        gasSig.append (0.04);
        break;
    case 65:
        gasSig.append (0.04);
        break;
    case 66:
        gasSig.append (0.04);
        break;
    case 67:
        gasSig.append (0.04);
        break;
    case 68:
        gasSig.append (0.02);
        break;
    case 69:
        gasSig.append (0.02);
        break;
    case 70:
        gasSig.append (0.02);
        break;
    case 71:
        gasSig.append (0.02);
        break;
    case 72:
        gasSig.append (0.02);
        break;
    case 73:
        gasSig.append (0.02);
        break;
    case 74:
        gasSig.append (0.02);
        break;
    case 75:
        gasSig.append (0.02);
        break;
    case 76:
        gasSig.append (0.02);
        break;
    case 77:
        gasSig.append (0.02);
        break;
    case 78:
        gasSig.append (0.02);
        break;
    case 79:
        gasSig.append (0.02);
        break;
    case 80:
        gasSig.append (0.02);
        break;
    case 81:
        gasSig.append (0.02);
        break;
    case 82:
        gasSig.append (0.02);
        break;
    case 83:
        gasSig.append (0);
        break;
    case 84:
        gasSig.append (0.02);
        break;
    case 85:
        gasSig.append (0.02);
        break;
    case 86:
        gasSig.append (0.02);
        break;
    case 87:
        gasSig.append (0.04);
        break;
    case 88:
        gasSig.append (0.22);
        break;
    case 89:
        gasSig.append (2.18);

        demoCounterGas=0;
        break;

    }

    myGasData.setCo2Data (gasSig);

    Q_EMIT SimulatorGasData (myGasData);

    RepGasParamResult myGasParamData;

    myGasParamData.setExpvals_co2 (5);
    myGasParamData.setInspvals_co2 (0);
    myGasParamData.setRespiratoryrate (12);
    myGasParamData.setAtmpressure (101.3);

    Q_EMIT SimulatorGasParamData(myGasParamData);

    gasSig.clear();


}
