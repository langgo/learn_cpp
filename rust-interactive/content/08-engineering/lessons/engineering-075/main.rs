#[expect(dead_code, reason = "保留兼容入口")]
fn compatibility() -> u32 { 7 }

fn main() {
    println!("ready");
}
