import pandas as pd
import sqlite3

df = pd.read_csv("data/particles.csv", header=None)

df.columns = [
    "step", "particle_id", "name",
    "x", "y", "z",
    "vx", "vy", "vz",
    "mass", "radius"
]

conn = sqlite3.connect("simulation.db")
cursor = conn.cursor()

cursor.execute("DROP TABLE IF EXISTS particles")

cursor.execute("""
CREATE TABLE particles (
    step INTEGER,
    particle_id INTEGER,
    name TEXT,
    x REAL,
    y REAL,
    z REAL,
    vx REAL,
    vy REAL,
    vz REAL,
    mass REAL,
    radius REAL
);
""")

df.to_sql("particles", conn, if_exists="append", index=False)

conn.commit()

cursor.execute("DROP TABLE IF EXISTS kinetic_energy_by_step")

cursor.execute("""
CREATE TABLE kinetic_energy_by_step AS
SELECT 
    step,
    SUM(0.5 * mass * (vx*vx + vy*vy + vz*vz)) AS total_ke
FROM particles
GROUP BY step
ORDER BY step;
""")

cursor.execute("DROP TABLE IF EXISTS velocity_magnitude")

cursor.execute("""
CREATE TABLE velocity_magnitude AS
SELECT 
    step,
    particle_id,
    name,
    SQRT(vx*vx + vy*vy + vz*vz) AS speed
FROM particles;
""")

cursor.execute("DROP TABLE IF EXISTS avg_speed_by_step")

cursor.execute("""
CREATE TABLE avg_speed_by_step AS
SELECT 
    step,
    AVG(SQRT(vx*vx + vy*vy + vz*vz)) AS avg_speed
FROM particles
GROUP BY step;
""")

cursor.execute("DROP TABLE IF EXISTS center_of_mass")

cursor.execute("""
CREATE TABLE center_of_mass AS
SELECT
    step,
    SUM(mass * x) / SUM(mass) AS com_x,
    SUM(mass * y) / SUM(mass) AS com_y,
    SUM(mass * z) / SUM(mass) AS com_z
FROM particles
GROUP BY step;
""")

cursor.execute("DROP TABLE IF EXISTS total_momentum")

cursor.execute("""
CREATE TABLE total_momentum AS
SELECT
    step,
    SUM(mass * vx) AS px,
    SUM(mass * vy) AS py,
    SUM(mass * vz) AS pz
FROM particles
GROUP BY step;
""")

cursor.execute("DROP TABLE IF EXISTS distance_from_origin")

cursor.execute("""
CREATE TABLE distance_from_origin AS
SELECT 
    step,
    particle_id,
    name,
    SQRT(x*x + y*y + z*z) AS distance
FROM particles;
""")

cursor.execute("DROP TABLE IF EXISTS distance_from_com")

cursor.execute("""
CREATE TABLE distance_from_com AS
SELECT
    p.step,
    p.particle_id,
    p.name,
    SQRT(
        (p.x - c.com_x)*(p.x - c.com_x) +
        (p.y - c.com_y)*(p.y - c.com_y) +
        (p.z - c.com_z)*(p.z - c.com_z)
    ) AS dist_to_com
FROM particles p
JOIN center_of_mass c
ON p.step = c.step;
""")

cursor.execute("DROP TABLE IF EXISTS system_spread")

cursor.execute("""
CREATE TABLE system_spread AS
SELECT
    step,
    AVG(
        (x - com_x)*(x - com_x) +
        (y - com_y)*(y - com_y) +
        (z - com_z)*(z - com_z)
    ) AS variance_radius
FROM particles
JOIN center_of_mass USING(step)
GROUP BY step;
""")

conn.commit()

print("\nKinetic Energy")
print(pd.read_sql_query("SELECT * FROM kinetic_energy_by_step", conn))

print("\nCenter of Mass")
print(pd.read_sql_query("SELECT * FROM center_of_mass", conn))

print("\nAvg Speed")
print(pd.read_sql_query("SELECT * FROM avg_speed_by_step", conn))

print("\nTotal Momentum")
print(pd.read_sql_query("SELECT * FROM total_momentum", conn))

conn.close()