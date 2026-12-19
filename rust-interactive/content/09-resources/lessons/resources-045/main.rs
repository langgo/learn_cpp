struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}
fn make(name: &'static str) -> Mark {
    println!("rhs {name}");
    Mark(name)
}
fn main() {
    let mut assigned = Mark("assigned old");
    println!("assigned before={}", assigned.0);
    assigned = make("assigned new");
    println!("assigned={}", assigned.0);
    drop(assigned);

    let mut current = Mark("old");
    let old = std::mem::replace(&mut current, make("new"));
    println!("replaced; current={}", current.0);
    drop(old);
    println!("old handled");
    drop(current);
}
