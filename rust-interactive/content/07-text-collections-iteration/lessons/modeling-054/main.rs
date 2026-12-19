#[derive(Debug)]
struct Config { entries: Vec<(String, String)> }
impl Config {
    fn parse(text: &str) -> Result<Self, &'static str> {
        let mut entries: Vec<(String, String)> = Vec::new();
        for line in text.lines() {
            let (key, value) = line.split_once(':').ok_or("missing colon")?;
            if key.is_empty() { return Err("empty key"); }
            if key.contains('\r') || value.contains('\r') { return Err("residual carriage return"); }
            if entries.iter().any(|(old, _)| old == key) { return Err("duplicate key"); }
            entries.push((String::from(key), String::from(value)));
        }
        Ok(Self { entries })
    }
    fn set(&mut self, key: &str, value: &str) -> Result<(), &'static str> {
        if key.is_empty() || key.contains([':', '\n', '\r']) || value.contains(['\n', '\r']) {
            return Err("invalid setting");
        }
        for (existing_key, existing_value) in &mut self.entries {
            if existing_key == key { *existing_value = String::from(value); return Ok(()); }
        }
        self.entries.push((String::from(key), String::from(value)));
        Ok(())
    }
    fn render(&self) -> String {
        self.entries.iter().map(|(key, value)| format!("{key}:{value}"))
            .collect::<Vec<_>>().join("\n")
    }
}
fn main() {
    let mut config = Config::parse("name:old\ntheme:dark\nowner:ops").expect("fixed valid input");
    config.set("name", "new").expect("valid update");
    println!("{}", config.render());
    let before = config.render();
    let rejected = config.set("name", "bad\nvalue");
    println!("rejected={rejected:?} unchanged={}", before == config.render());
    println!("duplicate={}", Config::parse("name:a\nname:b").is_err());
    println!("malformed={}", Config::parse("broken").is_err());
}
