use serde::Deserialize;

#[derive(Debug, PartialEq, Eq, Deserialize)]
#[serde(try_from = "u8")]
struct Percent(u8);

impl TryFrom<u8> for Percent {
    type Error = &'static str;

    fn try_from(value: u8) -> Result<Self, Self::Error> {
        if value <= 100 {
            Ok(Percent(value))
        } else {
            Err("out of range")
        }
    }
}

fn main() {
    for input in ["80", "150"] {
        match serde_json::from_str::<Percent>(input) {
            Ok(percent) => println!("ok={}", percent.0),
            Err(error) => println!("err={error}"),
        }
    }
}
