function similarity = cosine_similarity(A, B)
  Anorm = norm(A);
  Bnorm = norm(B); %unde Enorm????!!!!

  dot_product = dot(A, B);
  similarity = dot_product / (Anorm * Bnorm);
end
