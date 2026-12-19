macro_rules! value { ($x:expr) => { $x }; }

macro_rules! general_first {
    ($input:expr) => { "computed" };
    (const $input:expr) => { "explicit" };
}

macro_rules! specific_first {
    (const $input:expr) => { "explicit" };
    ($input:expr) => { "computed" };
}

fn main() {
    println!("{}", value!(const { 2 + 3 }));
    println!("general={} specific={}", general_first!(const { 5 }), specific_first!(const { 5 }));
    println!("ordinary={}", specific_first!(2 + 3));
}
