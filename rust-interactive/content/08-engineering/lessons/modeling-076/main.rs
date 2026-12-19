mod validated {
#[derive(Debug)]
pub struct Percent(u32);
impl Percent {
    pub fn new(value: u32) -> Result<Self, String> {
        if value > 100 {
            Err(format!("percent {value} exceeds 100"))
        } else {
            Ok(Self(value))
        }
    }
    pub fn get(&self) -> u32 { self.0 }
}
}
use validated::Percent;
fn main() {
    println!("ok {}", Percent::new(40).unwrap().get());
    println!("err {}", Percent::new(101).unwrap_err());
    let value = Percent::new(100).unwrap();
    println!("max {}", value.get());
}
