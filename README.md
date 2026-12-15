ThermaFoot: Point-of-Care Thermal Screening for Early Diabetic Foot Ulcer Detection

ThermaFoot is a portable, non-contact, low-cost point-of-care screening prototype engineered to detect early pre-ulcerative neuropathic inflammation in diabetic patients. Built with an ESP32 (NodeMCU-32S), MLX90614 infrared thermometer, and an SSD1306 OLED display, it measures bilateral plantar foot temperature asymmetry (Δ T) offline in seconds.
Recognition: Winner of the Smart India Hackathon (SIH) 2026 Internal Qualifier at SRM Institute of Science and Technology (Kattankulathur) and Top 100 Finalist (Team Bug Busters | Problem Statement ID: SIH26213).

🩺 Clinical Problem & Scientific Basis

• The Burden: India faces a rapidly growing diabetic population (90.2 million adults as of 2025), where 80–85% of diabetes-related lower-limb amputations are preceded by preventable foot ulcers.
• Validated Biomarker: Clinical trials (Armstrong et al.; Lavery et al.) demonstrate that a plantar temperature difference of Δ T ≥ 2.2°C between corresponding contralateral sites on the left and right feet is an early biomarker of subclinical neuropathic inflammation—appearing weeks before visible skin breakdown.
• Frugal Engineering Impact: Replaces ₹2,00,000+ clinical thermal imaging cameras with a rugged, offline point-of-care prototype costing under ₹2,000 (a ~99% cost reduction), designed specifically for Primary Health Centers (PHCs) and rural community health workers.

⚙️ Hardware Architecture & Wiring

Component	Role	Interface / Pinout
NodeMCU-32S (ESP32)
	Edge Microcontroller & FSM Controller	Shared I²C Bus: GPIO 21 (SDA), GPIO 22 (SCL)
MLX90614
	Non-Contact Medical IR Temperature Sensor	I²C (SDA → D21, SCL → D22, VIN → 3.3V, GND → GND)
SSD1306 OLED (128×64)
	Guided Point-of-Care User Interface	I²C Address 0x3C (SDA → D21, SCL → D22)
Trigger Input (D19)
	State-Machine Scan Trigger	GPIO 19 (INPUT_PULLUP, active-low trigger to GND)


Engineering Highlights in Firmware

• Shared I²C Bus Synchronization: Initializes Wire.begin(21, 22) once, brings up the timing-sensitive MLX90614 sensor first, and initializes the SSD1306 OLED (-1 reset pin) afterward to prevent I²C bus deadlocks.
• 3-State Finite State Machine (FSM):
	• State 0 (Left Foot Scan): Captures non-contact plantar temperature \(T_{L}\) on trigger press.
	• State 1 (Right Foot Scan & Risk Classification): Captures contralateral temperature \(T_{R}\), computes \(\Delta T = \vert{}T_L - T_R\vert{}\), and flags HIGH RISK if Δ T ≥ 2.2°C or SAFE if Δ T < 2.2°C.
	• State 2 (Reset): Clears buffers for the next patient screening.

📂 Repository Structure

• firmware/ThermaFoot_Alpha.ino — Complete ESP32 C++ firmware implementing the 3-state FSM, I²C initialization sequence, and OLED diagnostic UI.
• docs/ThermaFoot_SIH2026_Deck.pdf — Smart India Hackathon 2026 technical pitch deck, component identification guide, and clinical references.

📚 Clinical References

1. Armstrong, D. G., Lavery, L. A., et al. — Skin temperature monitoring reduces the incidence of diabetic foot ulceration.
2. Siddiqui, N. A., et al. — Applications of infrared thermography in diabetic foot assessment.
3. Pecoraro, R. E., et al. — Pathways to diabetic limb amputation.

👥 Team & Mentorship (Team Bug Busters — SRMIST)

• Team Leader & Hardware/Firmware Lead: Om Samantaray (B.Tech Biomedical Engineering, SRMIST)
• Team Member: Atharvi Priyadarshani Badoni,Jahnavi Rajesh, Mohd Rehan, Simran Gupta, Siddhi Modi
• Faculty Mentor: Dr. Deboleena Sadhukhan (Department of Biomedical Engineering, SRMIST)
• Industry Mentor: Roslyn Singh Ahluwalia (Founder, Zayra)
