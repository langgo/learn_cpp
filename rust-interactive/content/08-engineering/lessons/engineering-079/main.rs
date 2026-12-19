#![forbid(unsafe_code)]
mod helper {
    pub fn doubled(value: u32) -> u32 { value * 2 }
}
fn main() { println!("value={}", helper::doubled(3)); }
