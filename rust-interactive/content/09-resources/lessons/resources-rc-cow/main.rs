use std::rc::Rc;
fn main(){
    let mut doc = Rc::new(String::from("draft"));
    let observer = Rc::downgrade(&doc);
    Rc::make_mut(&mut doc).push('!');
    println!("observer={}", observer.upgrade().is_some());
    let snapshot = Rc::clone(&doc);
    Rc::make_mut(&mut doc).push('?');
    println!("edited={doc}; old={snapshot}");
}
