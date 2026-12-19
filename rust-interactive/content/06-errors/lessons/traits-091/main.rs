use std::str::FromStr;
#[derive(Debug, PartialEq)]
struct Meter(u32);
#[derive(Debug, PartialEq)]
enum MeterError { MissingSuffix, BadNumber }
impl FromStr for Meter {
    type Err = MeterError;
    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let digits = s.strip_suffix('m').ok_or(MeterError::MissingSuffix)?;
        let value = digits.parse::<u32>().map_err(|_| MeterError::BadNumber)?;
        Ok(Meter(value))
    }
}
fn main() {
    println!("{:?}", "12m".parse::<Meter>());
    println!("{:?}", "12".parse::<Meter>());
    println!("{:?}", " 12m".parse::<Meter>());
}
