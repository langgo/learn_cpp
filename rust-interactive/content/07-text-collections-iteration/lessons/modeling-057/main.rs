struct Tree { parents: Vec<Option<usize>> }
impl Tree {
    fn new(count: usize) -> Self { Self { parents: vec![None; count] } }
    fn set_parent(&mut self, child: usize, parent: Option<usize>) -> Result<(), &'static str> {
        let count = self.parents.len();
        if child >= count || parent.is_some_and(|node| node >= count) { return Err("invalid index"); }
        let mut cursor = parent;
        for _ in 0..count {
            let Some(node) = cursor else { self.parents[child] = parent; return Ok(()); };
            if node >= count { return Err("invalid chain"); }
            if node == child { return Err("cycle"); }
            cursor = self.parents[node];
        }
        if cursor.is_some() { return Err("cyclic chain"); }
        self.parents[child] = parent;
        Ok(())
    }
    fn parent(&self, child: usize) -> Option<usize> { self.parents[child] }
}
fn main() {
    let mut tree = Tree::new(3);
    tree.set_parent(1, Some(0)).expect("valid edge");
    tree.set_parent(2, Some(1)).expect("valid edge");
    println!("root_before={:?}", tree.parent(0));
    println!("reject_root={:?}", tree.set_parent(0, Some(2)));
    println!("root_after={:?}", tree.parent(0));
    println!("invalid={:?}", tree.set_parent(2, Some(3)));
    println!("reparent_b={:?} parent={:?}", tree.set_parent(2, Some(0)), tree.parent(2));
}
