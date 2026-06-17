// ============================================================
//  SOBREVIVIR EL ANIO - Simulador de Finanzas Personales
//  Programacion I - TP Integrador (Parte 1)
//  Tecnico Universitario en Programacion
// ============================================================

#include <iostream>
#include <string>
#include <cstdlib>   // rand(), srand()
#include <ctime>     // time()

using namespace std;

int main()
{
    srand(time(0));  // Inicializar semilla aleatoria una sola vez

    // ================================================================
    // (1) VARIABLES DE SESION - persisten entre partidas
    // ================================================================
    int    sesion_partidas        = 0;
    float  sesion_mejor_patrimonio = 0;
    string sesion_mejor_jugador   = "";

    // ================================================================
    // (2) MENU PRINCIPAL
    // ================================================================
    int opcion_menu = 0;

    while (opcion_menu != 4)
    {
        system("cls");
        cout << "============================================" << endl;
        cout << "         SOBREVIVIR EL ANIO                " << endl;
        cout << "   Simulador de Finanzas en Argentina       " << endl;
        cout << "============================================" << endl;
        cout << "  1. Nueva Partida                          " << endl;
        cout << "  2. Highscore de la sesion                 " << endl;
        cout << "  3. Glosario Financiero                    " << endl;
        cout << "  4. Salir                                  " << endl;
        cout << "============================================" << endl;
        cout << "  Ingrese una opcion: ";
        cin  >> opcion_menu;

        switch (opcion_menu)
        {

        // ============================================================
        // OPCION 1 - NUEVA PARTIDA
        // ============================================================
        case 1:
        {
            system("cls");

            // --------------------------------------------------------
            // (3) VARIABLES DE PARTIDA
            // --------------------------------------------------------

            // --- Jugador ---
            string nombre_jugador = "";

            // --- Economicas principales ---
            float sueldo            = 500000.0;   // Sueldo bruto inicial
            float saldo_pesos       = 0.0;        // Dinero disponible en cuenta
            float fondo_emergencia  = 0.0;        // Reserva para imprevistos

            // --- Instrumentos de inversion ---
            int   dolares           = 0;          // Cantidad de USD
            float btc               = 0.0;        // Fraccion de Bitcoin
            float sp500             = 0.0;        // Cuotas de ETF S&P 500

            // --- Precios de instrumentos ---
            float precio_dolar      = 1100.0;     // Precio inicial del USD
            float precio_btc        = 65000.0;    // Precio inicial del BTC (en USD)
            float precio_sp500      = 500.0;      // Precio inicial cuota S&P (en USD)

            // --- Inflacion y gastos ---
            const float INFLACION   = 0.07;       // 7% mensual fijo
            float gastos_alquiler   = 180000.0;
            float gastos_servicios  = 45000.0;
            float gastos_transporte = 30000.0;
            float gastos_comida     = 80000.0;
            float gastos_fijos      = gastos_alquiler + gastos_servicios
                                    + gastos_transporte + gastos_comida;

            // --- Contadores y acumuladores ---
            int   meses_en_rojo          = 0;     // Meses consecutivos sin cubrir gastos
            int   meses_sin_fondo        = 0;     // Meses que paso sin fondo de emergencia
            float ahorro_maximo          = -9999999.0;
            float ahorro_minimo          =  9999999.0;
            int   mes_mejor              = 0;
            int   mes_peor               = 0;
            float inflacion_acumulada    = 1.0;   // Multiplicador acumulado
            bool  game_over              = false;

            // --- Auxiliares de menu ---
            int opcion_dist  = 0;   // Distribucion del sobrante
            int opcion_instr = 0;   // Instrumento de inversion
            int opcion_gasto = 0;   // Gastar o no en eventos opcionales

            // --------------------------------------------------------
            // Solicitar nombre del jugador
            // --------------------------------------------------------
            cout << "============================================" << endl;
            cout << "          NUEVA PARTIDA                     " << endl;
            cout << "============================================" << endl;
            cout << endl;
            cout << "  Ingresa tu nombre: ";
            cin  >> nombre_jugador;

            system("cls");
            cout << "============================================" << endl;
            cout << "  Bienvenido/a, " << nombre_jugador << "!" << endl;
            cout << "============================================" << endl;
            cout << endl;
            cout << "  Es enero. Acabas de conseguir tu primer" << endl;
            cout << "  trabajo como recien recibido/a." << endl;
            cout << "  Sueldo inicial: $500.000" << endl;
            cout << "  Tu objetivo: sobrevivir los 12 meses" << endl;
            cout << "  sin que la inflacion te coma." << endl;
            cout << endl;
            cout << "  Buena suerte. La vas a necesitar." << endl;
            cout << endl;
            cout << "  Presiona ENTER para comenzar...";
            cin.ignore();
            cin.get();

            // --------------------------------------------------------
            // (4) CICLO PRINCIPAL - 12 MESES
            // --------------------------------------------------------
            for (int mes = 1; mes <= 12 && !game_over; mes++)
            {
                system("cls");

                // Nombres de los meses
                string nombre_mes = "";
                switch (mes)
                {
                case 1:  nombre_mes = "ENERO";      break;
                case 2:  nombre_mes = "FEBRERO";    break;
                case 3:  nombre_mes = "MARZO";      break;
                case 4:  nombre_mes = "ABRIL";      break;
                case 5:  nombre_mes = "MAYO";       break;
                case 6:  nombre_mes = "JUNIO";      break;
                case 7:  nombre_mes = "JULIO";      break;
                case 8:  nombre_mes = "AGOSTO";     break;
                case 9:  nombre_mes = "SEPTIEMBRE"; break;
                case 10: nombre_mes = "OCTUBRE";    break;
                case 11: nombre_mes = "NOVIEMBRE";  break;
                case 12: nombre_mes = "DICIEMBRE";  break;
                }

                cout << "============================================" << endl;
                cout << "  MES " << mes << " - " << nombre_mes << endl;
                cout << "  Jugador: " << nombre_jugador << endl;
                cout << "============================================" << endl;
                cout << endl;

                // ----------------------------------------------------
                // (5) EVENTOS FIJOS DEL MES
                // ----------------------------------------------------

                // Aumento paritario (meses 4, 7 y 10)
                if (mes == 4 || mes == 7 || mes == 10)
                {
                    float aumento = sueldo * 0.15;
                    sueldo += aumento;
                    cout << "  ** AUMENTO PARITARIO **" << endl;
                    cout << "  Tu sueldo subio un 15%: $" << sueldo << endl;
                    cout << "  (Pero la inflacion acumulada ya supero ese numero...)" << endl;
                    cout << endl;
                }

                // Deposito de garantia (mes 1)
                if (mes == 1)
                {
                    cout << "  ** DEPOSITO DE GARANTIA **" << endl;
                    cout << "  Te mudas a tu primer depa. Pago inicial:" << endl;
                    cout << "  -$180.000 de deposito de garantia." << endl;
                    saldo_pesos -= 180000.0;
                    cout << endl;
                }

                // Aguinaldo (meses 6 y 12)
                if (mes == 6 || mes == 12)
                {
                    float aguinaldo = sueldo * 0.5;
                    saldo_pesos += aguinaldo;
                    cout << "  ** AGUINALDO (SAC) **" << endl;
                    cout << "  Cobras medio sueldo extra: +$" << aguinaldo << endl;
                    cout << "  El SAC existe porque el sueldo no" << endl;
                    cout << "  ajusta continuamente. Usalo bien." << endl;
                    cout << endl;
                }

                // Actualizacion del alquiler (mes 9)
                if (mes == 9)
                {
                    gastos_alquiler *= 1.4;
                    gastos_fijos = gastos_alquiler + gastos_servicios
                                 + gastos_transporte + gastos_comida;
                    cout << "  ** ACTUALIZACION DEL ALQUILER **" << endl;
                    cout << "  Tu casero actualizo el alquiler." << endl;
                    cout << "  Nuevo alquiler: $" << gastos_alquiler << "/mes" << endl;
                    cout << endl;
                }

                // ----------------------------------------------------
                // (6) COBRAR SUELDO
                // ----------------------------------------------------
                saldo_pesos += sueldo;

                cout << "  Sueldo cobrado:      $" << sueldo << endl;
                cout << "  Gastos fijos:        $" << gastos_fijos
                     << "  (suben 7% c/mes)" << endl;
                cout << endl;

                // ----------------------------------------------------
                // (7) IMPREVISTOS ALEATORIOS
                // ----------------------------------------------------

                // Nombres de los 12 imprevistos posibles
                string imprevisto_nombre[12] = {
                    "Se rompio el lavarropas",
                    "Visita medica inesperada",
                    "Multa de transito",
                    "Tecnico de internet",
                    "Regalo de cumpleanios obligado",
                    "Subio la cuota del gimnasio",
                    "Cena o salida social ineludible",
                    "Se rompio la pantalla del celular",
                    "Subio la expensa del edificio",
                    "Mini escapada de ultimo momento",
                    "Black Friday - oferta irresistible",
                    "Regalos de fin de anio"
                };

                float imprevisto_costo[12] = {
                    70000, 45000, 30000, 25000, 35000, 15000,
                    50000, 80000, 20000, 90000, 60000, 55000
                };

                int cantidad_imprevistos = 0;
                float total_imprevistos  = 0.0;

                // Primer imprevisto: 70% de chance
                int dado1 = rand() % 100;
                if (dado1 < 70)
                {
                    int idx = rand() % 12;
                    cout << "  [!] IMPREVISTO: " << imprevisto_nombre[idx] << endl;
                    cout << "      Costo: -$" << imprevisto_costo[idx] << endl;
                    total_imprevistos += imprevisto_costo[idx];
                    cantidad_imprevistos++;

                    // Segundo imprevisto: 15% de chance
                    int dado2 = rand() % 100;
                    if (dado2 < 15)
                    {
                        idx = rand() % 12;
                        cout << "  [!] IMPREVISTO: " << imprevisto_nombre[idx] << endl;
                        cout << "      Costo: -$" << imprevisto_costo[idx] << endl;
                        total_imprevistos += imprevisto_costo[idx];
                        cantidad_imprevistos++;

                        // Tercer imprevisto: 10% de chance
                        int dado3 = rand() % 100;
                        if (dado3 < 10)
                        {
                            idx = rand() % 12;
                            cout << "  [!] IMPREVISTO: " << imprevisto_nombre[idx] << endl;
                            cout << "      Costo: -$" << imprevisto_costo[idx] << endl;
                            total_imprevistos += imprevisto_costo[idx];
                            cantidad_imprevistos++;
                        }
                    }
                }

                if (cantidad_imprevistos == 0)
                {
                    cout << "  [ok] Sin imprevistos este mes. Buen mes!" << endl;
                }
                else
                {
                    cout << "  Total imprevistos: -$" << total_imprevistos << endl;
                    cout << endl;

                    // Cubrir imprevistos: primero con fondo de emergencia
                    if (fondo_emergencia >= total_imprevistos)
                    {
                        fondo_emergencia -= total_imprevistos;
                        cout << "  >> Cubierto con el fondo de emergencia." << endl;
                        cout << "     Fondo restante: $" << fondo_emergencia << endl;
                    }
                    else if (fondo_emergencia > 0)
                    {
                        float resto = total_imprevistos - fondo_emergencia;
                        cout << "  >> Fondo de emergencia insuficiente!" << endl;
                        cout << "     Se usaron: $" << fondo_emergencia << " del fondo." << endl;
                        fondo_emergencia = 0;
                        saldo_pesos -= resto;
                        cout << "     El resto se desconto del saldo: -$" << resto << endl;
                    }
                    else
                    {
                        saldo_pesos -= total_imprevistos;
                        meses_sin_fondo++;
                        cout << "  >> No tenes fondo de emergencia!" << endl;
                        cout << "     Se desconto directo del saldo." << endl;
                    }
                }

                cout << endl;

                // ----------------------------------------------------
                // (8) PAGAR GASTOS FIJOS
                // ----------------------------------------------------
                saldo_pesos -= gastos_fijos;

                cout << "--------------------------------------------" << endl;
                if (saldo_pesos < 0)
                {
                    cout << "  SALDO TRAS GASTOS: -$" << (saldo_pesos * -1)
                         << " EN ROJO!" << endl;
                    meses_en_rojo++;
                }
                else
                {
                    cout << "  SALDO TRAS GASTOS: $" << saldo_pesos << endl;
                    meses_en_rojo = 0; // Resetear contador de meses consecutivos
                }
                cout << "  Fondo de emergencia: $" << fondo_emergencia << endl;
                cout << "--------------------------------------------" << endl;
                cout << endl;

                // --- Game Over: 3 meses consecutivos en rojo ---
                if (meses_en_rojo >= 3)
                {
                    system("cls");
                    cout << "============================================" << endl;
                    cout << "              GAME OVER                     " << endl;
                    cout << "============================================" << endl;
                    cout << endl;
                    cout << "  Tres meses seguidos en rojo." << endl;
                    cout << "  Te fuiste a vivir a lo de tus viejos." << endl;
                    cout << endl;
                    cout << "  Sobreviviste " << mes << " meses." << endl;
                    game_over = true;

                    cout << endl;
                    cout << "  Presiona ENTER para continuar...";
                    cin.ignore();
                    cin.get();
                    break;
                }

                // Si el saldo es negativo no puede invertir
                if (saldo_pesos <= 0)
                {
                    cout << "  Sin sobrante para invertir este mes." << endl;

                    // Actualizar precios igual
                    precio_dolar *= 1.05;
                    if (mes % 2 == 0)
                        precio_btc *= 1.25;
                    else
                        precio_btc *= 0.80;
                    precio_sp500 *= 1.01;
                    inflacion_acumulada *= (1 + INFLACION);
                    gastos_fijos *= (1 + INFLACION);
                    gastos_alquiler *= (1 + INFLACION);
                    gastos_servicios *= (1 + INFLACION);
                    gastos_transporte *= (1 + INFLACION);
                    gastos_comida *= (1 + INFLACION);

                    // Registrar peor mes
                    if (saldo_pesos < ahorro_minimo)
                    {
                        ahorro_minimo = saldo_pesos;
                        mes_peor = mes;
                    }

                    cout << endl;
                    cout << "  Presiona ENTER para continuar...";
                    cin.ignore();
                    cin.get();
                    continue;
                }

                // ----------------------------------------------------
                // (9) DECISION: DISTRIBUCION DEL SOBRANTE
                // ----------------------------------------------------
                float sobrante = saldo_pesos;

                cout << "  SOBRANTE DEL MES: $" << sobrante << endl;
                cout << endl;
                cout << "  Como distribu�s tu sobrante?" << endl;
                cout << "  (El resto queda como fondo de emergencia)" << endl;
                cout << endl;
                cout << "  1. 25% inversion  - 75% fondo emergencia" << endl;
                cout << "  2. 50% inversion  - 50% fondo emergencia" << endl;
                cout << "  3. 75% inversion  - 25% fondo emergencia" << endl;
                cout << "  4. 100% inversion -  0% fondo emergencia" << endl;
                cout << endl;
                cout << "  Opcion: ";
                cin  >> opcion_dist;

                float porcentaje_inversion = 0.0;
                switch (opcion_dist)
                {
                case 1: porcentaje_inversion = 0.25; break;
                case 2: porcentaje_inversion = 0.50; break;
                case 3: porcentaje_inversion = 0.75; break;
                case 4: porcentaje_inversion = 1.00; break;
                default: porcentaje_inversion = 0.50; break;
                }

                float capital_a_invertir = sobrante * porcentaje_inversion;
                float capital_a_fondo    = sobrante - capital_a_invertir;

                fondo_emergencia += capital_a_fondo;
                saldo_pesos       = 0; // El sobrante se distribuye, no queda en cuenta

                cout << endl;
                cout << "  A invertir:          $" << capital_a_invertir << endl;
                cout << "  Al fondo emergencia: $" << capital_a_fondo    << endl;
                cout << endl;

                // ----------------------------------------------------
                // (10) DECISION: INSTRUMENTO DE INVERSION
                // ----------------------------------------------------
                if (capital_a_invertir > 0)
                {
                    cout << "--------------------------------------------" << endl;
                    cout << "  En que instrumento invertis?" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << endl;
                    cout << "  1. PESOS EN CUENTA" << endl;
                    cout << "     + Liquidez inmediata, sin riesgo" << endl;
                    cout << "     - Perdes 7% de valor por mes por inflacion" << endl;
                    cout << endl;
                    cout << "  2. DOLARES (USD)"  << endl;
                    cout << "     + Reserva de valor historica en Argentina" << endl;
                    cout << "     - Este anio el peso le gano al dolar en" << endl;
                    cout << "       algunos periodos. No siempre ganas." << endl;
                    cout << "     Precio actual: $" << precio_dolar << " por USD" << endl;
                    cout << endl;
                    cout << "  3. BITCOIN (BTC)" << endl;
                    cout << "     + Alto potencial de ganancia" << endl;
                    cout << "     - Muy volatil: puede subir 25% o caer 20%" << endl;
                    cout << "       en un solo mes. Riesgo alto." << endl;
                    cout << "     Precio actual: USD " << precio_btc << " por BTC" << endl;
                    cout << endl;
                    cout << "  4. S&P 500 (ETF)" << endl;
                    cout << "     + Crecimiento historico estable (~1% mensual)" << endl;
                    cout << "     - Pensado para el largo plazo. No da" << endl;
                    cout << "       resultados rapidos espectaculares." << endl;
                    cout << "     Precio actual: USD " << precio_sp500 << " por cuota" << endl;
                    cout << endl;
                    cout << "  Opcion: ";
                    cin  >> opcion_instr;

                    switch (opcion_instr)
                    {
                    case 1:
                    {
                        // Guardar en pesos: se suma al saldo
                        saldo_pesos += capital_a_invertir;
                        cout << endl;
                        cout << "  Guardaste $" << capital_a_invertir << " en pesos." << endl;
                        cout << "  Ojo: la inflacion los licua un 7% por mes." << endl;
                        break;
                    }
                    case 2:
                    {
                        // Comprar dolares
                        int usd_comprados = (int)(capital_a_invertir / precio_dolar);
                        dolares += usd_comprados;
                        cout << endl;
                        cout << "  Compraste " << usd_comprados << " USD." << endl;
                        cout << "  Total dolares: " << dolares << " USD" << endl;
                        break;
                    }
                    case 3:
                    {
                        // Comprar BTC: primero convertir pesos a USD, luego a BTC
                        float usd_disponibles = capital_a_invertir / precio_dolar;
                        float btc_comprado    = usd_disponibles / precio_btc;
                        btc += btc_comprado;
                        cout << endl;
                        cout << "  Compraste " << btc_comprado << " BTC." << endl;
                        cout << "  Total BTC: " << btc << " BTC" << endl;
                        break;
                    }
                    case 4:
                    {
                        // Comprar S&P 500: primero convertir pesos a USD, luego a cuotas
                        float usd_disponibles  = capital_a_invertir / precio_dolar;
                        float cuotas_compradas = usd_disponibles / precio_sp500;
                        sp500 += cuotas_compradas;
                        cout << endl;
                        cout << "  Compraste " << cuotas_compradas << " cuotas de S&P 500." << endl;
                        cout << "  Total S&P: " << sp500 << " cuotas" << endl;
                        break;
                    }
                    default:
                    {
                        saldo_pesos += capital_a_invertir;
                        cout << endl;
                        cout << "  Capital guardado en pesos." << endl;
                        break;
                    }
                    }
                }

                // ----------------------------------------------------
                // (11) ACTUALIZAR PRECIOS DE INSTRUMENTOS
                // ----------------------------------------------------

                // Dolar: sube ~5% mensual (menos que inflacion)
                precio_dolar *= 1.05;

                // BTC: volatil. Meses pares +25%, impares -20%
                // Meses 6 y 11: evento extremo
                if (mes == 6)
                    precio_btc *= 1.60;
                else if (mes == 11)
                    precio_btc *= 0.50;
                else if (mes % 2 == 0)
                    precio_btc *= 1.25;
                else
                    precio_btc *= 0.80;

                // S&P 500: +1% mensual estable
                precio_sp500 *= 1.01;

                // Actualizar inflacion acumulada
                inflacion_acumulada *= (1 + INFLACION);

                // Los pesos en cuenta se licuan con la inflacion
                saldo_pesos /= (1 + INFLACION);

                // El fondo de emergencia en pesos tambien se licua
                fondo_emergencia /= (1 + INFLACION);

                // Actualizar gastos fijos para el proximo mes
                gastos_fijos      *= (1 + INFLACION);
                gastos_alquiler   *= (1 + INFLACION);
                gastos_servicios  *= (1 + INFLACION);
                gastos_transporte *= (1 + INFLACION);
                gastos_comida     *= (1 + INFLACION);

                // ----------------------------------------------------
                // (12) REGISTRAR MEJOR Y PEOR MES
                // ----------------------------------------------------
                float sobrante_neto = capital_a_invertir + capital_a_fondo;

                if (sobrante_neto > ahorro_maximo)
                {
                    ahorro_maximo = sobrante_neto;
                    mes_mejor     = mes;
                }
                if (sobrante_neto < ahorro_minimo)
                {
                    ahorro_minimo = sobrante_neto;
                    mes_peor      = mes;
                }

                // ----------------------------------------------------
                // (13) TIP EDUCATIVO DEL MES
                // ----------------------------------------------------
                cout << endl;
                cout << "--------------------------------------------" << endl;
                cout << "  TIP DEL MES:" << endl;

                switch (mes)
                {
                case 1:
                    cout << "  La INFLACION es el aumento sostenido de" << endl;
                    cout << "  los precios. Tus $500k de hoy valen menos" << endl;
                    cout << "  cada mes que pasa." << endl;
                    break;
                case 2:
                    cout << "  El FONDO DE EMERGENCIA cubre imprevistos" << endl;
                    cout << "  sin tener que vender inversiones a perdida." << endl;
                    cout << "  Se recomienda tener 3-6 meses de gastos." << endl;
                    break;
                case 3:
                    cout << "  El COSTO DE OPORTUNIDAD es lo que resignas" << endl;
                    cout << "  al elegir. Dejar plata en pesos 'sin hacer" << endl;
                    cout << "  nada' tiene un costo: la inflacion." << endl;
                    break;
                case 4:
                    cout << "  Tu sueldo subio 15% pero la inflacion" << endl;
                    cout << "  acumulada ya supera ese numero. Eso se" << endl;
                    cout << "  llama caida del SALARIO REAL." << endl;
                    break;
                case 5:
                    cout << "  DIVERSIFICAR es distribuir el dinero en" << endl;
                    cout << "  varios instrumentos para no depender de uno" << endl;
                    cout << "  solo. No pongas todos los huevos en una" << endl;
                    cout << "  canasta." << endl;
                    break;
                case 6:
                    cout << "  El AGUINALDO (SAC) es un derecho laboral." << endl;
                    cout << "  Existe porque el sueldo no ajusta" << endl;
                    cout << "  continuamente. Si la inflacion es alta," << endl;
                    cout << "  igual perdes poder adquisitivo." << endl;
                    break;
                case 7:
                    cout << "  La VOLATILIDAD mide cuanto varia el precio" << endl;
                    cout << "  de un activo. Bitcoin es muy volatil: puede" << endl;
                    cout << "  hacerte rico o dejarte en cero en un mes." << endl;
                    break;
                case 8:
                    cout << "  La LIQUIDEZ es que tan facil podes convertir" << endl;
                    cout << "  un activo en efectivo. El cash es lo mas" << endl;
                    cout << "  liquido; una propiedad, lo menos." << endl;
                    break;
                case 9:
                    cout << "  La INDEXACION ajusta contratos segun la" << endl;
                    cout << "  inflacion. Tu alquiler se actualizo asi." << endl;
                    cout << "  Protege al duenio pero te afecta a vos." << endl;
                    break;
                case 10:
                    cout << "  El S&P 500 es un indice de las 500 empresas" << endl;
                    cout << "  mas grandes de EE.UU. Invertir en su ETF es" << endl;
                    cout << "  apostar al crecimiento del capitalismo." << endl;
                    break;
                case 11:
                    cout << "  El BITCOIN tuvo un mes extremo. Asi es la" << endl;
                    cout << "  ESPECULACION: ganancias y perdidas enormes" << endl;
                    cout << "  en poco tiempo. No es para todos los perfiles." << endl;
                    break;
                case 12:
                    cout << "  El PATRIMONIO REAL es lo que vale tu dinero" << endl;
                    cout << "  ajustado por inflacion. No alcanza con tener" << endl;
                    cout << "  mas pesos: hay que ganarle a la inflacion." << endl;
                    break;
                }
                cout << "--------------------------------------------" << endl;
                cout << endl;
                cout << "  Presiona ENTER para el siguiente mes...";
                cin.ignore();
                cin.get();

            } // fin del for (12 meses)

            // --------------------------------------------------------
            // (14) RESUMEN FINAL DE LA PARTIDA
            // --------------------------------------------------------
            if (!game_over)
            {
                system("cls");
                cout << "============================================" << endl;
                cout << "         FIN DEL ANIO - RESUMEN FINAL       " << endl;
                cout << "  Jugador: " << nombre_jugador << endl;
                cout << "============================================" << endl;
                cout << endl;

                // Calcular patrimonio total en pesos al valor actual
                float patrimonio_pesos      = saldo_pesos + fondo_emergencia;
                float patrimonio_dolares    = dolares * precio_dolar;
                float patrimonio_btc        = btc * precio_btc * precio_dolar;
                float patrimonio_sp500      = sp500 * precio_sp500 * precio_dolar;
                float patrimonio_total      = patrimonio_pesos + patrimonio_dolares
                                            + patrimonio_btc + patrimonio_sp500;

                // Patrimonio real: valor actual / inflacion acumulada
                float patrimonio_real       = patrimonio_total / inflacion_acumulada;
                float patrimonio_inicial    = 500000.0 / inflacion_acumulada;
                                            // Equivalente al sueldo inicial en pesos de hoy

                cout << "  DESGLOSE DE PATRIMONIO:" << endl;
                cout << "  Pesos + fondo emergencia: $" << patrimonio_pesos    << endl;
                cout << "  Dolares ("<<dolares<<" USD):         $" << patrimonio_dolares << endl;
                cout << "  Bitcoin ("<<btc<<" BTC):       $" << patrimonio_btc  << endl;
                cout << "  S&P 500 ("<<sp500<<" cuotas):  $" << patrimonio_sp500 << endl;
                cout << "  ----------------------------------------" << endl;
                cout << "  PATRIMONIO TOTAL:          $" << patrimonio_total   << endl;
                cout << "  PATRIMONIO REAL (ajustado): $" << patrimonio_real  << endl;
                cout << endl;

                cout << "  ESTADISTICAS DEL ANIO:" << endl;
                cout << "  Mejor mes (mes " << mes_mejor << "): +$"   << ahorro_maximo     << endl;
                cout << "  Peor mes  (mes " << mes_peor  << "):  $"   << ahorro_minimo     << endl;
                cout << "  Meses sin fondo de emergencia: "           << meses_sin_fondo   << endl;
                cout << "  Inflacion acumulada del anio:  "
                     << (inflacion_acumulada - 1) * 100 << "%" << endl;
                cout << endl;

                // --- Determinar final ---
                cout << "--------------------------------------------" << endl;
                if (patrimonio_real > patrimonio_inicial * 1.10)
                {
                    cout << "  RESULTADO: Le ganaste a la inflacion!" << endl;
                    cout << "  Sobreviviste el anio con DIGNIDAD." << endl;
                    cout << "  Sos un crack de las finanzas personales." << endl;
                }
                else if (patrimonio_real >= patrimonio_inicial * 0.90)
                {
                    cout << "  RESULTADO: Empataste con la inflacion." << endl;
                    cout << "  No perdiste, pero tampoco ganaste." << endl;
                    cout << "  Mantenerse en Argentina ya es un logro." << endl;
                }
                else
                {
                    cout << "  RESULTADO: La inflacion te comio." << endl;
                    cout << "  Tu dinero vale menos que en enero." << endl;
                    cout << "  El proximo anio, inverte mas temprano." << endl;
                }
                cout << "--------------------------------------------" << endl;

                // --- Actualizar highscore de sesion ---
                sesion_partidas++;
                if (patrimonio_real > sesion_mejor_patrimonio)
                {
                    sesion_mejor_patrimonio = patrimonio_real;
                    sesion_mejor_jugador    = nombre_jugador;
                }
            }
            else
            {
                // Game over: igual sumar a sesion
                sesion_partidas++;
            }

            cout << endl;
            cout << "  Presiona ENTER para volver al menu...";
            cin.ignore();
            cin.get();

            break; // fin case 1
        }

        // ============================================================
        // OPCION 2 - HIGHSCORE DE LA SESION
        // ============================================================
        case 2:
        {
            system("cls");
            cout << "============================================" << endl;
            cout << "         HIGHSCORE DE LA SESION             " << endl;
            cout << "============================================" << endl;
            cout << endl;

            if (sesion_partidas == 0)
            {
                cout << "  Todavia no se jugo ninguna partida." << endl;
                cout << "  Inicia una partida para ver el ranking!" << endl;
            }
            else
            {
                cout << "  Partidas jugadas:    " << sesion_partidas        << endl;
                cout << "  Mejor jugador/a:     " << sesion_mejor_jugador   << endl;
                cout << "  Mejor patrimonio real: $" << sesion_mejor_patrimonio << endl;
            }

            cout << endl;
            cout << "  Presiona ENTER para volver al menu...";
            cin.ignore();
            cin.get();
            break;
        }

        // ============================================================
        // OPCION 3 - GLOSARIO FINANCIERO
        // ============================================================
        case 3:
        {
            int opcion_glosario = 0;
            while (opcion_glosario != 11)
            {
                system("cls");
                cout << "============================================" << endl;
                cout << "          GLOSARIO FINANCIERO               " << endl;
                cout << "============================================" << endl;
                cout << "  1.  Inflacion"                  << endl;
                cout << "  2.  Poder adquisitivo"          << endl;
                cout << "  3.  Salario real vs nominal"    << endl;
                cout << "  4.  Fondo de emergencia"        << endl;
                cout << "  5.  Diversificacion"            << endl;
                cout << "  6.  Costo de oportunidad"       << endl;
                cout << "  7.  Volatilidad"                << endl;
                cout << "  8.  Liquidez"                   << endl;
                cout << "  9.  Indexacion"                 << endl;
                cout << "  10. ETF y S&P 500"              << endl;
                cout << "  11. Volver al menu principal"   << endl;
                cout << "============================================" << endl;
                cout << "  Opcion: ";
                cin  >> opcion_glosario;

                system("cls");
                cout << "============================================" << endl;

                switch (opcion_glosario)
                {
                case 1:
                    cout << "  INFLACION" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Aumento generalizado y sostenido de los" << endl;
                    cout << "  precios. Con 7% mensual, en un anio los" << endl;
                    cout << "  precios suben ~125%. Lo que hoy cuesta" << endl;
                    cout << "  $100, en un anio cuesta $225." << endl;
                    break;
                case 2:
                    cout << "  PODER ADQUISITIVO" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Cuanto podes comprar con tu dinero." << endl;
                    cout << "  Si los precios suben y tu sueldo no, tu" << endl;
                    cout << "  poder adquisitivo cae. Podes tener mas" << endl;
                    cout << "  pesos y estar peor que antes." << endl;
                    break;
                case 3:
                    cout << "  SALARIO REAL vs SALARIO NOMINAL" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Nominal: el numero en tu recibo de sueldo." << endl;
                    cout << "  Real: cuanto podes comprar con ese sueldo." << endl;
                    cout << "  Si la inflacion supera tu aumento, tu" << endl;
                    cout << "  salario real cae aunque cobres mas pesos." << endl;
                    break;
                case 4:
                    cout << "  FONDO DE EMERGENCIA" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Reserva de dinero liquido para imprevistos." << endl;
                    cout << "  Evita que tengas que endeudarte o vender" << endl;
                    cout << "  inversiones a perdida ante un gasto inesperado." << endl;
                    cout << "  Se recomienda tener entre 3 y 6 meses de gastos." << endl;
                    break;
                case 5:
                    cout << "  DIVERSIFICACION" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Distribuir el dinero en distintos activos" << endl;
                    cout << "  para no depender de uno solo." << endl;
                    cout << "  'No pongas todos los huevos en la misma" << endl;
                    cout << "  canasta.' Si uno cae, los otros compensan." << endl;
                    break;
                case 6:
                    cout << "  COSTO DE OPORTUNIDAD" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  El valor de la mejor alternativa que" << endl;
                    cout << "  resignas al tomar una decision." << endl;
                    cout << "  Dejar plata en pesos sin invertir tiene" << endl;
                    cout << "  un costo: perder frente a la inflacion." << endl;
                    break;
                case 7:
                    cout << "  VOLATILIDAD" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Cuanto varia el precio de un activo." << endl;
                    cout << "  Bitcoin es muy volatil: +25% un mes," << endl;
                    cout << "  -20% el siguiente. El S&P 500 es mucho" << endl;
                    cout << "  mas estable." << endl;
                    break;
                case 8:
                    cout << "  LIQUIDEZ" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Que tan rapido podes convertir un activo" << endl;
                    cout << "  en efectivo sin perder valor." << endl;
                    cout << "  Efectivo = maxima liquidez." << endl;
                    cout << "  Un departamento = muy baja liquidez." << endl;
                    break;
                case 9:
                    cout << "  INDEXACION" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  Ajuste periodico de un contrato segun" << endl;
                    cout << "  un indice de inflacion." << endl;
                    cout << "  Tu alquiler se indexo en septiembre." << endl;
                    cout << "  Protege al que cobra, te afecta al que paga." << endl;
                    break;
                case 10:
                    cout << "  ETF y S&P 500" << endl;
                    cout << "--------------------------------------------" << endl;
                    cout << "  S&P 500: indice de las 500 empresas mas" << endl;
                    cout << "  grandes de EE.UU. (Apple, Google, etc.)" << endl;
                    cout << "  ETF: fondo que replica ese indice. Permite" << endl;
                    cout << "  invertir en 500 empresas con una sola compra," << endl;
                    cout << "  con bajo costo y de forma automatica." << endl;
                    break;
                case 11:
                    break;
                default:
                    break;
                }

                if (opcion_glosario != 11)
                {
                    cout << "============================================" << endl;
                    cout << endl;
                    cout << "  Presiona ENTER para volver al glosario...";
                    cin.ignore();
                    cin.get();
                }
            }
            break;
        }

        // ============================================================
        // OPCION 4 - SALIR
        // ============================================================
        case 4:
        {
            system("cls");
            cout << "============================================" << endl;
            cout << "  Hasta la proxima!" << endl;
            cout << "  Record�: la inflacion no descansa." << endl;
            cout << "============================================" << endl;
            break;
        }

        default:
            break;

        } // fin switch menu principal

    } // fin while menu principal

    return 0;
}
