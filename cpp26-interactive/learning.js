(() => {
  'use strict';
  const ids = course => course.chapters.flatMap(chapter => chapter.lessons.map(lesson => lesson.id));
  function lessonAddress(chapterIndex, lessonIndex) {
    const chapterNumber = String(chapterIndex + 1).padStart(2, '0');
    const lessonNumber = String(lessonIndex + 1).padStart(2, '0');
    const number = `ch${chapterNumber}-${lessonNumber}`;
    return { chapterNumber, number, hash:`#${number}` };
  }
  function routes(course) { return [{id:'all',title:'完整目录',description:'按主题查看全部知识点，适合查阅与完整学习。',lessonIds:ids(course)},...(course.learningPaths ?? [])]; }
  function route(course,id) { return routes(course).find(item=>item.id===id) ?? routes(course)[0]; }
  function next(course,pathId,current) { const order=route(course,pathId).lessonIds,index=order.indexOf(current);return index<0?order[0]:order[index+1] ?? null; }
  function previous(course,pathId,current) { const order=route(course,pathId).lessonIds,index=order.indexOf(current);return index<0?null:order[index-1] ?? null; }
  function firstPending(course,pathId,completed) { const order=route(course,pathId).lessonIds;return order.find(id=>!completed.has(id)) ?? order[0]; }
  function progress(course,pathId,completed) { const order=route(course,pathId).lessonIds;return {completed:order.filter(id=>completed.has(id)).length,total:order.length}; }
  globalThis.CppLearning={lessonAddress,routes,route,next,previous,firstPending,progress};
})();
