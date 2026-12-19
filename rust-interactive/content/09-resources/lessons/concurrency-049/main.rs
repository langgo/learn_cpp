use std::sync::OnceLock;
fn main() {
    let mut config = OnceLock::new();
    let mut loads = 0;
    config.get_or_init(|| { loads += 1; format!("version{loads}") });
    let taken = config.take();
    println!("taken={taken:?} empty={}", config.get().is_none());
    let next = config.get_or_init(|| { loads += 1; format!("version{loads}") });
    println!("next={next} loads={loads}");
}
